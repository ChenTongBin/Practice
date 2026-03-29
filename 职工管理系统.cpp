#include "WorkerManage.h";
#include "AbstractWorker.h";

int main() {
	WorkerManage wm;
	int choise = 0;

	while (true) {
		wm.ShowMenu();
		cout << "请输入你要使用功能的编号：";
		cin >> choise;
		switch (choise) {
			//退出系统
		case 0:
			wm.ExitSystem();
			break;
			//增加员工
		case 1:
			wm.Add();
			break;
			//显示员工
		case 2:
			wm.Show();
			break;
			//删除员工
		case 3:
			wm.Del();
			break;
			//修改员工
		case 4:
			wm.Mod();
			break;
			//查找员工
		case 5:
			wm.Seek();
			break;
			//排序员工
		case 6:
			wm.Sort();
			break;
			//清空文档
		case 7:
			wm.Clean();
			break;
		default:
			cout << "功能输入错误！" << endl;
			system("pause");
			system("cls");
			break;
		}
		
	}
	return 0;
}