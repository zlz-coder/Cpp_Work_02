#include "card_operations.h"
#include <stdexcept>

int main() {
	using namespace card; // 使用 card 命名空间的标题/分隔线函数
	using namespace std;

	// 1. 系统初始化：显示标题
	title("Campus Card System（校园一卡通消费管理系统）");

	// 2. 输入学生数量（含输入格式校验）
	int studentCount;
	while (true) {
		try {
			cout << "请输入学生数量（正整数）: ";
			cin >> studentCount;

			if (cin.fail() || studentCount <= 0) {
				cin.clear();
				cin.ignore(1000, '\n');
				throw runtime_error("学生数量必须为正整数，请重新输入！");
			}
			break; // 输入正确，退出循环
		}
		catch (const exception& e) {
			cout << "输入异常: " << e.what() << endl;
		}
	}

	// 3. 动态创建账户数组并录入信息
	Card* userCards = createCards(studentCount);
	inputCards(userCards, studentCount);

	// 4. 示例操作：对第一个账户执行充值、消费、查询
	try {
		// 充值 100 元（使用默认手续费率 2%）
		deposit(userCards[0], 100.0);
		cout << "\n【操作】对 " << userCards[0].name << " 充值 100 元（手续费 2%）" << endl;

		// 消费 8.5 元（食堂午餐）
		spend(userCards[0], 8.5, "食堂午餐");

		// 查询余额（常引用）
		showBalance(userCards[0]);

		// 查询学号（指向常量的指针）
		viewStudentID(&userCards[0]);

		// 金额单位转换（元→分）
		int balanceInCent = toCent(userCards[0].balance);
		cout << userCards[0].name << " 余额换算为分: " << balanceInCent << " 分" << endl;
	}
	catch (const exception& e) {
		cout << "操作异常: " << e.what() << endl;
	}

	// 5. 生成并打印所有账户的报表
	cout << "\n【账户报表】所有学生一卡通信息" << endl;
	printReport(userCards, studentCount);

	// 6. 释放动态内存（防止内存泄漏）
	destroyCards(userCards);

	// 暂停程序，查看输出结果（Windows 系统）
	system("pause");
	return 0;
}