#include "card_operations.h"
#include <stdexcept>   // 异常处理相关头文件
#include <cstdlib>     // exit() 函数头文件

// 命名空间 card 下的函数实现
namespace card {
	// 打印分隔线
	void printLine(char c, int len) {
		for (int i = 0; i < len; ++i) {
			std::cout << c;
		}
		std::cout << std::endl;
	}

	// 打印功能标题
	void title(const std::string& s) {
		std::cout << "\n==== " << s << " ====\n";
	}
}

// 动态内存分配：创建账户数组（含内存分配异常处理）
Card* createCards(int n) {
	try {
		Card* p = new Card[n]; // 申请 n 个 Card 类型的动态内存
		return p;
	}
	catch (const std::bad_alloc& e) { // 捕获内存分配失败异常
		std::cerr << "内存分配失败: " << e.what() << std::endl;
		exit(EXIT_FAILURE); // 异常退出程序
	}
}

// 释放动态内存（防止内存泄漏）
void destroyCards(Card* p) {
	delete[] p; // 与 new[] 成对使用，释放数组内存
	p = nullptr; // 避免野指针
}

// 录入账户信息（含输入异常处理：非法格式、负余额）
void inputCards(Card* arr, int n) {
	for (int i = 0; i < n; ++i) {
		try {
			std::cout << "请输入学号、姓名和初始余额: ";
			std::cin >> arr[i].id >> arr[i].name >> arr[i].balance;

			// 检测输入格式错误（如输入非数字）
			if (std::cin.fail()) {
				std::cin.clear(); // 清除错误状态
				std::cin.ignore(1000, '\n'); // 忽略缓冲区残留数据
				throw std::runtime_error("输入格式错误，请输入正确的数据类型（学号：整数，余额：数字）");
			}

			// 检测初始余额为负数
			if (arr[i].balance < 0) {
				throw std::invalid_argument("初始余额不能为负数！");
			}

			arr[i].transactions = 0; // 初始化交易次数为 0
		}
		catch (const std::exception& e) { // 捕获所有标准异常
			std::cout << "输入异常: " << e.what() << "，请重新输入！" << std::endl;
			i--; // 重新录入当前账户（回退索引）
		}
	}
}

// 充值功能（带默认手续费率，更新余额和交易次数）
void deposit(Card& c, double amount, double fee) {
	if (amount < 0) {
		throw std::invalid_argument("充值金额不能为负数！");
	}
	double actualAmount = amount * (1.0 - fee); // 扣除手续费后的实际到账金额
	c.balance += actualAmount;
	c.transactions++; // 交易次数 +1
}

// 消费功能（无项目名称，函数重载1）
bool spend(Card& c, double cost) {
	try {
		if (cost < 0) {
			throw std::invalid_argument("消费金额不能为负数！");
		}
		if (c.balance < cost) {
			throw std::runtime_error("余额不足，消费失败！");
		}

		c.balance -= cost;
		c.transactions++; // 交易次数 +1
		return true; // 消费成功
	}
	catch (const std::exception& e) { // 捕获消费异常
		std::cout << "异常提示: " << e.what() << std::endl;
		return false; // 消费失败
	}
}

// 消费功能（带项目名称，函数重载2）
bool spend(Card& c, double cost, const std::string& item) {
	std::cout << "消费项目: " << item << std::endl;
	return spend(c, cost); // 调用无项目名称的重载函数
}

// 常引用查询余额（确保余额不被修改）
void showBalance(const Card& c) {
	std::cout << std::fixed << std::setprecision(2); // 固定两位小数输出
	std::cout << c.name << " 当前余额为: " << c.balance << " 元" << std::endl;
}

// 指向常量的指针查询学号（确保学号不被修改）
void viewStudentID(const Card* p) {
	if (p != nullptr) { // 防止空指针访问
		std::cout << "账户ID（学号）为: " << p->id << std::endl;
	}
	else {
		throw std::runtime_error("空指针访问，无法查询学号！");
	}
}

// 金额单位转换（元→分，使用 static_cast 安全转换）
int toCent(double amount) {
	if (amount < 0) {
		throw std::invalid_argument("转换金额不能为负数！");
	}
	return static_cast<int>(amount * 100); // 元 → 分（如 9.80 元 → 980 分）
}

// 生成账户报表（格式化表格输出）
void printReport(const Card* arr, int n) {
	using namespace card; // 使用 card 命名空间的 printLine 函数
	using namespace std;

	printLine('='); // 打印等号分隔线（标题栏上方）

	// 设置表格列格式：左对齐（ID、姓名），右对齐（余额、交易次数）
	cout << left << setw(8) << "ID"
		<< setw(12) << "Name"
		<< right << setw(14) << "Balance(元)"
		<< setw(14) << "Transactions" << endl;

	printLine('-'); // 打印横线分隔线（标题栏与数据之间）

	// 固定两位小数输出（余额）
	cout << fixed << setprecision(2);

	// 遍历输出所有账户数据
	for (int i = 0; i < n; ++i) {
		cout << left << setw(8) << arr[i].id
			<< setw(12) << arr[i].name
			<< right << setw(14) << arr[i].balance
			<< setw(14) << arr[i].transactions << endl;
	}

	printLine('='); // 打印等号分隔线（表格底部）
}