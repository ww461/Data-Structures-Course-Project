#ifndef FLIGHT_SYSTEM_H
#define FLIGHT_SYSTEM_H

#include "Flight.h"

const int TABLE_SIZE = 17; // 哈希表长度,装填因子0.5

class FlightSystem {
private:
    FlightNode* head;               // 主链表头指针（存所有航班）
    IndexNode* noTable[TABLE_SIZE]; // 航班号哈希表（拉链法，O(1)查找）
    IndexNode* dayTable[7];         // 星期索引表（0~6 对应 周一~周日，O(k)查找）

    //字符串hash函数
    int hashStr(const string& str) {
        int sum = 0;
        for (int i = 0; i < str.size(); ++i) {
            sum += (unsigned char)str[i];
        }
        return sum % TABLE_SIZE;
    }


    void printHeader() {
        cout << left << setw(10) << "航班号"
             << setw(10) << "起点站"
             << setw(10) << "终点站"
             << setw(18) << "航班期"
             << setw(10) << "起飞"
             << setw(10) << "到达"
             << setw(8)  << "机型"
             << setw(8)  << "票价" << endl;
        cout << "--------------------------------------------------------------------------------\n";
    }

    // 打印单条航班信息
    void printFlight(const Flight* f) {
        // 把 days 数组拼成 "1,2,4,5" 字符串输出
        string dayStr;
        for (int i = 0; i < f->dayCount; ++i) {
            if (i > 0) dayStr += ',';
            dayStr += char(f->days[i] + '0');
        }

        cout << left << setw(10) << f->no
             << setw(10) << f->from
             << setw(10) << f->to
             << setw(18) << dayStr
             << setw(10) << f->dep
             << setw(10) << f->arr
             << setw(8)  << f->type
             << setw(8)  << f->price << endl;
    }

public:
    FlightSystem() : head(nullptr) {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            noTable[i] = nullptr;
        }
        for (int i = 0; i < 7; ++i) {
            dayTable[i] = nullptr;
        }
    }

    ~FlightSystem() {
        // 1. 释放航班号哈希表节点
        for (int i = 0; i < TABLE_SIZE; ++i) {
            IndexNode* curr = noTable[i];
            while (curr != nullptr) {
                IndexNode* tmp = curr;
                curr = curr->next;
                delete tmp;
            }
        }
        // 2. 释放星期索引表节点
        for (int i = 0; i < 7; ++i) {
            IndexNode* curr = dayTable[i];
            while (curr != nullptr) {
                IndexNode* tmp = curr;
                curr = curr->next;
                delete tmp;
            }
        }
        // 3. 释放主链表中的航班实体
        while (head != nullptr) {
            FlightNode* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    // 添加航班：存入主链表，并建立航班号哈希索引 + 星期索引
    void addFlight(const Flight& f) {
        // 1. 头插法存入主链表
        FlightNode* newNode = new FlightNode(f);
        newNode->next = head;
        head = newNode;

        Flight* fPtr = &(newNode->data);

        // 2. 插入航班号哈希表
        int idx = hashStr(f.no);
        IndexNode* hNode = new IndexNode(fPtr);
        hNode->next = noTable[idx];
        noTable[idx] = hNode;

        // 3. 插入对应的星期索引桶（只存指针，不复制数据）
        for (int i = 0; i < f.dayCount; ++i) {
            int d = f.days[i];
            if (d >= 1 && d <= 7) {
                IndexNode* dNode = new IndexNode(fPtr);
                dNode->next = dayTable[d - 1];
                dayTable[d - 1] = dNode;
            }
        }
    }

    // 1. 按航班号查询（哈希表 O(1)）
    void queryByNo(const string& no) {
        int idx = hashStr(no);
        IndexNode* curr = noTable[idx];
        while (curr != nullptr) {
            if (curr->flightPtr->no == no) {
                printHeader();
                printFlight(curr->flightPtr);
                return;
            }
            curr = curr->next;
        }
        cout << "未找到航班号为 " << no << " 的记录！\n";
    }

    // 2. 按星期查询（星期索引表 O(k)）
    void queryByDay(int day) {
        if (day < 1 || day > 7) {
            cout << "输入无效，请输入 1 到 7 之间的数字！\n";
            return;
        }
        IndexNode* curr = dayTable[day - 1];
        if (curr == nullptr) {
            cout << "该日无执飞航班！\n";
            return;
        }
        printHeader();
        while (curr != nullptr) {
            printFlight(curr->flightPtr);
            curr = curr->next;
        }
    }

    // 3. 按起点站查询（遍历主链表 O(n)）
    void queryByFrom(const string& from) {
        FlightNode* curr = head;
        bool found = false;
        while (curr != nullptr) {
            if (curr->data.from == from) {
                if (!found) { printHeader(); found = true; }
                printFlight(&(curr->data));
            }
            curr = curr->next;
        }
        if (!found) cout << "未找到起点站为 " << from << " 的航班！\n";
    }

    // 4. 按终点站查询（遍历主链表 O(n)）
    void queryByTo(const string& to) {
        FlightNode* curr = head;
        bool found = false;
        while (curr != nullptr) {
            if (curr->data.to == to) {
                if (!found) { printHeader(); found = true; }
                printFlight(&(curr->data));
            }
            curr = curr->next;
        }
        if (!found) cout << "未找到终点站为 " << to << " 的航班！\n";
    }

    // 5. 按起飞时间查询（遍历主链表 O(n)）
    void queryByDep(int dep) {
        FlightNode* curr = head;
        bool found = false;
        while (curr != nullptr) {
            if (curr->data.dep == dep) {
                if (!found) { printHeader(); found = true; }
                printFlight(&(curr->data));
            }
            curr = curr->next;
        }
        if (!found) cout << "未找到起飞时间为 " << dep << " 的航班！\n";
    }

    // 6. 按到达时间查询（遍历主链表 O(n)）
    void queryByArr(int arr) {
        FlightNode* curr = head;
        bool found = false;
        while (curr != nullptr) {
            if (curr->data.arr == arr) {
                if (!found) { printHeader(); found = true; }
                printFlight(&(curr->data));
            }
            curr = curr->next;
        }
        if (!found) cout << "未找到到达时间为 " << arr << " 的航班！\n";
    }
};

#endif
