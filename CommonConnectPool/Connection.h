#pragma once
#include <mysql.h>
#include<iostream>
#include<ctime>
using namespace std;

//实现mysql数据库的操作


class Connection
{
public:

	Connection();// 初始化数据库连接

	~Connection();// 释放数据库连接

	bool connect(string ip, unsigned short port, 
				 string user, string password,
				 string dbname);// 连接数据库

	bool update(string sql);// 更新操作 insert、delete、update

	MYSQL_RES* query(string sql);// 查询操作 select




	void refreshAliveTime();//放入队列时刷新记录

	clock_t getAliveTime();//计算已存活的时间



private:
	MYSQL* _conn; // 表示和MySQL Server的一条连接
	clock_t _alivetime;//记录进入空闲状态后的起始存活时间（点）。
};