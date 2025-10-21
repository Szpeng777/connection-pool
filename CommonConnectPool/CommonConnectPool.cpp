#include"pch.h"
#include"CommonConnectPool.h"
#include"public.h"
#include<fstream>

ConnectionPool::ConnectionPool() {
	if (!loadConfigFile())
	{
		return;
	}
	//创建初始数量的连接
	//这一块是连接池启动的时候做的，这时候还没有其他的线程可以使用，
	//系统启动过程中去做的，所以这块不用考虑线程安全。
	//当系统启动以后，连接池运行开始以后，对队列的操作就得考虑线程安全
	//因为此时队列添加元素，只有当前线程在做。
	for (int i = 0; i < _initSize; ++i)
	{
		Connection* p = new Connection();
		p->connect(_ip, _port, _username, _password, _dbname);
		p->refreshAliveTime();//刷新一下开始空闲的起始时间。
		_connectionQue.push(p);
		_connectionCnt++;
	}



	//启动一个新的线程，作为连接的生产者
	//bind方便访问成员对象
	thread  produce(bind(&ConnectionPool::produceConnectionTask, this));
	produce.detach();


	//启动一个新的定时线程，扫描超过maxIdleTime时间的空闲连接，进行对应的连接回收
	thread  scanner(bind(&ConnectionPool::scannerConnectionTask, this));
	scanner.detach();
}


//线程安全的懒汉单例函数接口，获取连接池唯一的实例。
ConnectionPool* ConnectionPool::getConnectionPool() {
	static ConnectionPool pool;

	//对于静态局部对象的初始化，由编译器自动进行lock和unlock
	//编译器插入的锁机制就是为了确保只有一个线程能执行初始化
	return &pool;
}


//从配置文件中加载配置项
bool ConnectionPool::loadConfigFile() {
	//C语言实现：
	/*FILE* pf = fopen("mysql.ini", "r");
	if (pf == nullptr) {
		LOG("mysql.ini file is not exist!");
		return false;
	}*/
	ifstream ifs;
	ifs.open("mysql.ini", ios::in);
	if (!ifs.is_open())
	{
		LOG("mysql.ini file is not exist!");
		return false;
	}
	string str;
	while (getline(ifs, str)) {
		int idx = str.find('=', 0);
		if (idx == -1)
		{
			continue;
		}
		string key = str.substr(0, idx);
		int endIdx = str.find('\n', idx);
		string value = str.substr(idx+1, endIdx - idx - 1);

		if (key == "ip") {
			_ip = value;
		}
		else if (key == "port") {
			//`atoi`用于将**字符串转换成整数**
			_port = atoi(value.c_str());
		}
		else if (key == "username") {
			_username = value;
		}
		else if (key == "password") {
			_password = value;
		}
		else if (key == "dbname") {
			_dbname = value;//数据库名是字符串，不用atoi转换。
		}
		else if (key == "initSize") {
			_initSize = atoi(value.c_str());
		}
		else if (key == "maxSize") {
			_maxSize = atoi(value.c_str());
		}
		else if (key == "maxIdleTime") {
			_maxIdleTime = atoi(value.c_str());
		}
		else if (key == "connectionTimeOut") {
			_connectionTimeout = atoi(value.c_str());
		}
	}
	ifs.close();
	return true;
}


//给外部提供接口，从连接池中获取一个可用的空闲连接
shared_ptr<Connection> ConnectionPool::getConnection() {
	//条件变量和互斥锁是一块使用的
	unique_lock<mutex> lock(_queueMutex);
	//这里用while的原因和do while有点像，
	//目的是，当no_timeout时候，出循环要多判断一步，队列是否为空，不为空，就可以进行后面的操作
	while(_connectionQue.empty())
	{
		if (cv_status::timeout == cv.wait_for(lock, chrono::milliseconds(_connectionTimeout)))
		{
			if (_connectionQue.empty())
			{
				LOG("连接超时。。。获取连接失败！");
				return nullptr;
			}
		}
	}

	//智能指针自定义删除器
	//智能指针析构时，会把connection资源delete掉，相当于调用connection的析构函数。
	//这里需要自定义share_ptr的释放资源的方式，把connection直接归还到queue中去。
	//用lamada写一个删除器,保证我们的连接自动归还
	shared_ptr<Connection> sp(_connectionQue.front(),
		[&](Connection* pcon) {
			//这里是在服务器线程中调用的，所以一定要考虑队列的线程安全操作。
			unique_lock<mutex> lock(_queueMutex);
			pcon->refreshAliveTime();
			_connectionQue.push(pcon);
		}
	);
	//从队列里面把它删掉
	_connectionQue.pop();
	cv.notify_all();//消费完连接以后，通知生产者检查一下，如果队列空了，赶紧生产连接。
	return sp;
}


//判断队列里面是否有连接，如果有就锁，没有就创造，并且不超过最大连接数。
void ConnectionPool::produceConnectionTask() {
	//一直在查看，只要系统不关，连接池就一直在使用，这个线程就一直在工作。
	for (;;) {
		//生产者加锁。
		unique_lock<mutex> lock(_queueMutex);
		while (!_connectionQue.empty()) {
			cv.wait(lock);//队列不空，此时生产线程进入等待状态。
		}

		//连接数量未到达上限，可以创建新的连接。
		if (_connectionCnt < _maxSize)
		{
			Connection* p = new Connection();
			p->connect(_ip, _port, _username, _password, _dbname);
			p->refreshAliveTime();
			_connectionQue.push(p);
			_connectionCnt++;
		}
		
		cv.notify_one();//通知消费者线程，可以消费此连接。
		//消费者从等待变成阻塞状态。
	}
}


//扫描超过maxIdleTime时间的空闲连接，进行对应的连接回收
void ConnectionPool::scannerConnectionTask() {
	for (;;)
	{
		//通过sleep模拟定时效果
		this_thread::sleep_for(chrono::seconds(_maxIdleTime));
		//扫描整个队列，释放多余的连接
		//又可能造成队列删除，所以加锁。
		unique_lock<mutex> lock(_queueMutex);//互斥锁
		while (_connectionCnt > _initSize) {
			Connection* p = _connectionQue.front();
			if (p->getAliveTime() >= (_maxIdleTime*1000))
			{
				_connectionQue.pop();
				_connectionCnt--;
				delete p;
			}
			else
			{
				break;//队头的连接没有超过_maxIdleTime，其他链接肯定没有
			}
		}
	}
}