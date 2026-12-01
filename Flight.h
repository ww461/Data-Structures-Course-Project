#ifndef FLIGHT_H
#define FLIGHT_H

#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;

// 航班基础信息（全系统只存一份）
struct Flight {
    const char* no;    
    const char* from;   
    const char* to;     
    int  days;          // 掩码：bit0=周一 … bit6=周日
    int  dep;           
    int  arr;           
    const char* type;   
    int  price;         
};

// 主数据链表节点
struct FlightNode {
    Flight data;
    FlightNode* next;
    FlightNode(const Flight& f) : data(f), next(nullptr) {}
};

// 哈希索引节点（拉链法解决冲突，仅存指针节省空间）
struct IndexNode {
    Flight* flightPtr;  // 指向主链表中的实际航班数据
    IndexNode* next;
    IndexNode(Flight* ptr) : flightPtr(ptr), next(nullptr) {}
};

#endif