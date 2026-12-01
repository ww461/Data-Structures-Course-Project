#ifndef FLIGHT_SYSTEM_H
#define FLIGHT_SYSTEM_H

#include "Flight.h"

const int TABLE_SIZE = 17; // 选取质数作为哈希表长，减少冲突

class FlightSystem {
private:
    FlightNode* head; // 主链表头指针

    // 5个维度的指针哈希表（拉链法）
    IndexNode* noTable[TABLE_SIZE];
    IndexNode* fromTable[TABLE_SIZE];
    IndexNode* toTable[TABLE_SIZE];
    IndexNode* depTable[TABLE_SIZE];
    IndexNode* arrTable[TABLE_SIZE];

    // 字符串哈希函数 (BKDRHash)
    int hashStr(const char* str) {
        unsigned int seed = 131;
        unsigned int hash = 0;
        while (*str) {
            hash = hash * seed + (*str++);
        }
        return (hash & 0x7FFFFFFF) % TABLE_SIZE;
    }

    // 整数哈希函数
    int hashInt(int val) {
        return (val >= 0 ? val : -val) % TABLE_SIZE;
    }

    // 向指定哈希表中头插索引节点
    void insertIndex(IndexNode* table[], int idx, Flight* fPtr) {
        IndexNode* node = new IndexNode(fPtr);
        node->next = table[idx];
        table[idx] = node;
    }

    // 打印表头
    void printHeader() {
        cout << left << setw(10) << "航班号"
             << setw(10) << "起点站"
             << setw(10) << "终点站"
             << setw(16) << "航班期"
             << setw(10) << "起飞"
             << setw(10) << "到达"
             << setw(8)  << "机型"
             << setw(8)  << "票价" << endl;
        cout << "--------------------------------------------------------------------------------\n";
    }

    // 打印单条航班信息（含位掩码解码）
    void printFlight(const Flight* f) {
        // 解析 days 掩码为星期字符串
        char dayStr[20] = "";
        int pos = 0;
        for (int i = 0; i < 7; ++i) {
            if (f->days & (1 << i)) {
                if (pos > 0) dayStr[pos++] = ',';
                dayStr[pos++] = (i + 1) + '0';
            }
        }
        dayStr[pos] = '\0';

        // 格式化时间（如 855 补零打印为 0855）
        cout << left << setw(10) << f->no
             << setw(10) << f->from
             << setw(10) << f->to
             << setw(16) << dayStr
             << setfill('0') << right << setw(4) << f->dep << setfill(' ') << left << setw(6) << ""
             << setfill('0') << right << setw(4) << f->arr << setfill(' ') << left << setw(6) << ""
             << setw(8)  << f->type
             << setw(8)  << f->price << endl;
    }

    // 通用字符串哈希查询
    void searchByStr(IndexNode* table[], const char* key, int type) {
        int idx = hashStr(key);
        IndexNode* curr = table[idx];
        bool found = false;
        while (curr != nullptr) {
            const char* target = nullptr;
            if (type == 1) target = curr->flightPtr->no;
            else if (type == 2) target = curr->flightPtr->from;
            else if (type == 3) target = curr->flightPtr->to;

            if (strcmp(target, key) == 0) {
                if (!found) { printHeader(); found = true; }
                printFlight(curr->flightPtr);
            }
            curr = curr->next;
        }
        if (!found) cout << "未找到匹配的航班记录！\n";
    }

    // 通用整数哈希查询
    void searchByInt(IndexNode* table[], int key, int type) {
        int idx = hashInt(key);
        IndexNode* curr = table[idx];
        bool found = false;
        while (curr != nullptr) {
            int target = (type == 5) ? curr->flightPtr->dep : curr->flightPtr->arr;
            if (target == key) {
                if (!found) { printHeader(); found = true; }
                printFlight(curr->flightPtr);
            }
            curr = curr->next;
        }
        if (!found) cout << "未找到匹配的航班记录！\n";
    }

    // 释放单个哈希表内存
    void freeTable(IndexNode* table[]) {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            IndexNode* curr = table[i];
            while (curr != nullptr) {
                IndexNode* tmp = curr;
                curr = curr->next;
                delete tmp;
            }
        }
    }

public:
    FlightSystem() : head(nullptr) {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            noTable[i] = fromTable[i] = toTable[i] = depTable[i] = arrTable[i] = nullptr;
        }
    }

    ~FlightSystem() {
        freeTable(noTable);
        freeTable(fromTable);
        freeTable(toTable);
        freeTable(depTable);
        freeTable(arrTable);
        while (head != nullptr) {
            FlightNode* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    // 添加航班：存入主链表，并同步建立5个哈希索引
    void addFlight(const Flight& f) {
        FlightNode* newNode = new FlightNode(f);
        newNode->next = head;
        head = newNode;

        Flight* fPtr = &(newNode->data);
        insertIndex(noTable,   hashStr(f.no),   fPtr);
        insertIndex(fromTable, hashStr(f.from), fPtr);
        insertIndex(toTable,   hashStr(f.to),   fPtr);
        insertIndex(depTable,  hashInt(f.dep),  fPtr);
        insertIndex(arrTable,  hashInt(f.arr),  fPtr);
    }

    // 6种查询接口
    void queryByNo(const char* no)     { searchByStr(noTable, no, 1); }
    void queryByFrom(const char* from) { searchByStr(fromTable, from, 2); }
    void queryByTo(const char* to)     { searchByStr(toTable, to, 3); }
    void queryByDep(int dep)           { searchByInt(depTable, dep, 5); }
    void queryByArr(int arr)           { searchByInt(arrTable, arr, 6); }

    // 按星期查询（位运算，O(n)遍历主链表）
    void queryByDay(int day) {
        if (day < 1 || day > 7) {
            cout << "输入无效，请输入 1 到 7 之间的数字！\n";
            return;
        }
        int mask = 1 << (day - 1);
        FlightNode* curr = head;
        bool found = false;
        while (curr != nullptr) {
            if ((curr->data.days & mask) != 0) {
                if (!found) { printHeader(); found = true; }
                printFlight(&(curr->data));
            }
            curr = curr->next;
        }
        if (!found) cout << "该日无执飞航班！\n";
    }
};

#endif