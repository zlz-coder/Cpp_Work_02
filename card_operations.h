#ifndef CARD_OPERATIONS_H
#define CARD_OPERATIONS_H

#include <string>
#include <iostream>
#include <iomanip>

// 系统常量定义
const double FEE_RATE = 0.02;       // 充值手续费率
const double WARNING_BALANCE = 10.0; // 低余额警戒值

// 学生一卡通账户结构体声明
struct Card {
	int id;                  // 学号
	std::string name;        // 姓名
	double balance;          // 当前余额
	int transactions;        // 交易次数
};

// 命名空间声明，封装输出相关函数
namespace card {
	// 打印分隔线（默认 '-' 字符，长度 60）
	void printLine(char c = '-', int len = 60);
	// 打印功能标题
	void title(const std::string& s);
}

// 动态内存管理函数声明
Card* createCards(int n);                // 创建账户数组（动态内存分配）
void destroyCards(Card* p);              // 释放账户数组内存

// 账户信息录入函数声明
void inputCards(Card* arr, int n);       // 录入多个账户信息

// 账户操作函数声明
void deposit(Card& c, double amount, double fee = FEE_RATE); // 充值（带默认手续费）
bool spend(Card& c, double cost);                            // 消费（无项目名称）
bool spend(Card& c, double cost, const std::string& item);   // 消费（带项目名称，函数重载）

// 账户信息查询函数声明（常引用/指向常量的指针）
void showBalance(const Card& c);         // 常引用：查询余额（防止修改）
void viewStudentID(const Card* p);       // 指向常量的指针：查询学号（防止修改）

// 辅助工具函数声明
int toCent(double amount);               // 金额单位转换（元→分，static_cast 强制转换）
void printReport(const Card* arr, int n); // 生成账户报表（格式化输出）

#endif // CARD_OPERATIONS_H#pragma once
