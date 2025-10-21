/*    '_' "     */
#include"pch.h"
#include<iostream>
using namespace std;
#include"Connection.h"
#include"CommonConnectPool.h"

int main() {
	/*
	//1.单线程
	clock_t begin = clock();
	for (int i = 0; i < 1000; i++)
	{
		Connection conn;
		char sql[1024] = { 0 };
		sprintf(sql, "insert into user(name,age,sex)	values('%s',%d,'%s')", "zhangsan", 20, "male");
		//string ip, unsigned short port, string user, string password, string dbname
		//		 IP				 端口		  用户名		   密码				数据库名
		conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
		conn.update(sql);
	}
	clock_t end = clock();
	cout << "总耗时：" << end - begin << "ms" << endl;
	*/

	
	/*
	//2.单线程线程池
	clock_t begin = clock();
	ConnectionPool* Cpool = ConnectionPool::getConnectionPool();

	for (int i = 0; i < 1000; i++)
	{
		shared_ptr<Connection>sp = Cpool->getConnection();
		char sql[1024] = { 0 };
		sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
		sp->connect("127.0.0.1", 3306, "root", "henu", "chat");
		sp->update(sql);
	}
	clock_t end = clock();
	cout << "总耗时：" << end - begin << "ms" << endl;
	*/

	/*clock_t begin = clock();

	thread t1([]() {
		for (int i = 0; i < 250; i++)
		{
			Connection conn;
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
			conn.update(sql);
		}
	});
	thread t2([]() {
		for (int i = 0; i < 250; i++)
		{
			Connection conn;
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
			conn.update(sql);
		}
		});
	thread t3([]() {
		for (int i = 0; i < 250; i++)
		{
			Connection conn;
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
			conn.update(sql);
		}
		});
	thread t4([]() {
		for (int i = 0; i < 250; i++)
		{
			Connection conn;
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
			conn.update(sql);
		}
		});

	t1.join();
	t2.join();
	t3.join();
	t4.join();

	clock_t end = clock();
	cout << "总耗时：" << end - begin << "ms" << endl;*/


	//3.多线程
	Connection conn;
	conn.connect("127.0.0.1", 3306, "root", "henu", "chat");

	clock_t begin = clock();
	thread t1([]() {
		//ConnectionPool* Cpool = ConnectionPool::getConnectionPool();
		for (int i = 0; i < 250; i++) {
			/*shared_ptr<Connection>sp = Cpool->getConnection();
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			sp->connect("127.0.0.1", 3306, "root", "henu", "chat");
			sp->update(sql);*/

			Connection conn;
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
			conn.update(sql);
			}
	});
	thread t2([]() {
		//ConnectionPool* Cpool = ConnectionPool::getConnectionPool();
		for (int i = 0; i < 250; i++) {
			/*shared_ptr<Connection>sp = Cpool->getConnection();
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			sp->connect("127.0.0.1", 3306, "root", "henu", "chat");
			sp->update(sql);*/

			Connection conn;
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
			conn.update(sql);
		}
	});
	thread t3([]() {
		//ConnectionPool* Cpool = ConnectionPool::getConnectionPool();
		for (int i = 0; i < 250; i++) {
			/*shared_ptr<Connection>sp = Cpool->getConnection();
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			sp->connect("127.0.0.1", 3306, "root", "henu", "chat");
			sp->update(sql);*/

			Connection conn;
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
			conn.update(sql);
		}
	});
	thread t4([]() {
		//ConnectionPool* Cpool = ConnectionPool::getConnectionPool();
		for (int i = 0; i < 250; i++) {
			/*shared_ptr<Connection>sp = Cpool->getConnection();
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			sp->connect("127.0.0.1", 3306, "root", "henu", "chat");
			sp->update(sql);*/

			Connection conn;
			char sql[1024] = { 0 };
			sprintf(sql, "insert into user(name,age,sex) values('%s',%d,'%s')", "zhangsan", 20, "male");
			conn.connect("127.0.0.1", 3306, "root", "henu", "chat");
			conn.update(sql);
		}
	});
	t1.join();
	t2.join();
	t3.join();
	t4.join();
	clock_t end = clock();
	cout << "总耗时：" << end - begin << "ms" << endl;
	

	system("pause");

	return 0;

}