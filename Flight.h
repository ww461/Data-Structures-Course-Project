#ifndef FLIGHT_H
#define FLIGHT_H

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// 航班基础信息（全系统只存一份，放在主链表中）
struct Flight {
    string no;          // 航班号
    string from;        // 起点站
    string to;          // 终点站
    int days[7];        // 航班期（如 {1, 2, 4, 5}）
    int dayCount;       // 执飞天数
    int dep;            // 起飞时间（如 1055）
    int arr;            // 到达时间（如 1240）
    string type;        // 机型
    int price;          // 票价
};

// 主链表节点：存放完整的航班数据
struct FlightNode {
    Flight data;
    FlightNode* next;
    FlightNode(const Flight& f) : data(f), next(nullptr) {}
};

// 索引节点：只存指向主链表数据的指针，不重复拷贝航班数据
struct IndexNode {
    Flight* flightPtr;
    IndexNode* next;
    IndexNode(Flight* ptr) : flightPtr(ptr), next(nullptr) {}
};

#endif
