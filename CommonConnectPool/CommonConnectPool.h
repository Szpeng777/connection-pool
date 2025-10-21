#pragma once
//实现连接池功能模块
#include"public.h"
#include<queue>
#include<mutex>
#include"Connection.h"
#include<atomic>//原子类
#include<thread>//包含智能指针，绑定器
//线程通信操作，锁和条件变量
#include<condition_variable>
#include<string>
#include<functional>
//线程通信操作，锁和条件变量

class ConnectionPool
{
public:
	static ConnectionPool* getConnectionPool();//获取连接池对象实例



	//给外部提供接口，从连接池中获取一个可用的空闲连接
	//不加back，而是用智能指针，智能指针出作用域，自动析构，重定义析构，把删除改为放回
	//我们的软件不要过度依赖用户的操作。用户出的错误最多。
	//没有单独的线程，谁想用直接调用gC，gC运行在服务器创建的线程里面。

	shared_ptr<Connection> getConnection();//本质返回的还是一个Connection


	
private:
	ConnectionPool();//构造函数私有化

	bool loadConfigFile();//从配置文件中加载配置项


	//运行在独立的线程中，专门负责生产新连接。
	void produceConnectionTask();//生产者

	//启动一个新的定时线程，扫描超过maxIdleTime时间的空闲连接，进行对应的连接回收
	void scannerConnectionTask();


	string _ip;//mysql的ip地址
	unsigned short _port;//mysql的端口号
	string _username;//mysql用户名
	string _password;//mysql密码
	string _dbname;//连接的数据库名称


	int _initSize;//连接池初始连接量
	int _maxSize;//连接池的最大连接量
	int _maxIdleTime;//连接池最大空闲时间
	int _connectionTimeout;//连接池获取连接的超时时间


	queue<Connection*> _connectionQue;
	mutex _queueMutex;//维护连接队列的线程安全互斥锁
	atomic_int _connectionCnt;//记录连接所创建的connection连接的总数量,因为两个线程都用到了
	condition_variable cv;//设置条件变量，用于连接生产线程和消费线程的通信。
};