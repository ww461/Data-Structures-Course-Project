#include <iostream>
#include "FlightSystem.h"
using namespace std;

void showMenu() {
    cout << "\n====== 航班查询菜单 ======\n";
    cout << "1. 查航班号\n";
    cout << "2. 按起点站查\n";
    cout << "3. 按终点站查\n";
    cout << "4. 按航班日期查 (1-7)\n";
    cout << "5. 按起飞时间查 (如 1055 或 855)\n";
    cout << "6. 按到达时间查 (如 1240)\n";
    cout << "0. 退出\n";
    cout << "请选择: ";
}

// 辅助工具：将星期数组转为位掩码
int makeMask(int days[], int count) {
    int mask = 0;
    for (int i = 0; i < count; ++i) {
        mask |= (1 << (days[i] - 1));
    }
    return mask;
}

void initData(FlightSystem& sys) {
    int d1[] = {1, 2, 4, 5};          sys.addFlight({"CA1544", "合肥", "北京", makeMask(d1, 4), 1055, 1240, "733", 960});
    int d2[] = {1, 2, 3, 4, 5, 6, 7}; sys.addFlight({"MU5341", "上海", "广州", makeMask(d2, 7), 1420, 1615, "M90", 1280});
    int d3[] = {2, 4, 6};             sys.addFlight({"CZ3869", "重庆", "深圳", makeMask(d3, 3),  855, 1035, "733", 1010});
    int d4[] = {2, 3, 4, 6, 7};       sys.addFlight({"MU3682", "桂林", "南京", makeMask(d4, 5), 2050, 2215, "M90", 1380});
    int d5[] = {1, 2, 3, 4, 5, 6, 7}; sys.addFlight({"HU1836", "上海", "北京", makeMask(d5, 7),  940, 1120, "738", 1250});
    int d6[] = {1, 3, 4, 5, 7};       sys.addFlight({"CZ3528", "成都", "厦门", makeMask(d6, 5), 1510, 1650, "CRJ", 1060});
    int d7[] = {1, 3, 5, 6};          sys.addFlight({"MU4596", "昆明", "西安", makeMask(d7, 4), 1015, 1140, "328", 1160});
    int d8[] = {1, 3, 6};             sys.addFlight({"SC7425", "青岛", "海口", makeMask(d8, 3), 1920, 2120, "DH4", 1630});
}

int main() {
    FlightSystem sys;
    initData(sys);

    while (true) {
        showMenu();
        int choice;
        if (!(cin >> choice)) { // 防止输入非数字导致死循环
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "输入格式错误，请输入数字！\n";
            continue;
        }

        if (choice == 0) {
            cout << "感谢使用，再见！\n";
            break;
        }

        char strInput[50];
        int intInput;

        switch (choice) {
            case 1:
                cout << "请输入航班号 (如 CA1544): ";
                cin >> strInput;
                sys.queryByNo(strInput);
                break;
            case 2:
                cout << "请输入起点站 (如 上海): ";
                cin >> strInput;
                sys.queryByFrom(strInput);
                break;
            case 3:
                cout << "请输入终点站 (如 北京): ";
                cin >> strInput;
                sys.queryByTo(strInput);
                break;
            case 4:
                cout << "请输入查询星期 (1=周一 ... 7=周日): ";
                cin >> intInput;
                sys.queryByDay(intInput);
                break;
            case 5:
                cout << "请输入起飞时间 (如 0855 直接输入 855): ";
                cin >> intInput;
                sys.queryByDep(intInput);
                break;
            case 6:
                cout << "请输入到达时间 (如 1240): ";
                cin >> intInput;
                sys.queryByArr(intInput);
                break;
            default:
                cout << "无此选项，请重新选择！\n";
        }
    }
    return 0;
}