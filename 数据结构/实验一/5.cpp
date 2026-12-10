#include <iostream>
#include <thread>
#include <chrono>
#include <windows.h>
using namespace std;


const int maxisize = 10;


struct Queue
{
    int item[maxisize];
    int front;
    int rear;
};

void InitQueue(Queue *q)
{
    q->front = 0;
    q->rear = 0;
}

bool IsEmpty(Queue *q) { return q->front == q->rear; }
bool IsFull(Queue *q)  { return q->rear == maxisize; }

void CinQueue(Queue *q, int value)
{
    if (!IsFull(q))
        q->item[q->rear++] = value;   // ✅ rear 递增
}

bool CoutQueue(Queue *q, int &out)
{
    if (!IsEmpty(q))
    {
        out = q->item[q->front++];    // ✅ front 递增
        return true;
    }
    return false;
}

int FindQueue(Queue *q, int value)
{
    for (int p = q->front; p < q->rear; ++p)
        if (q->item[p] == value)
            return p - q->front;      // 相对位置
    return -1;
}

int main() {
  SetConsoleOutputCP(CP_UTF8);
    Queue one;
    InitQueue(&one);

    // 模拟排队：入队几个病人
    CinQueue(&one, 20261211);
    CinQueue(&one, 20261212);
    CinQueue(&one, 20261213);

    int target = 20261211;
    char stop = 0;

    while (!IsEmpty(&one))
    {
        cout << "按回车继续就诊，输入 q 退出: ";
        cin >> stop;
        if (stop == 'q') break;

        // 就诊（出队）
        int patient;
        CoutQueue(&one, patient);
        cout << "病人 " << patient << " 就诊中...\n";
        this_thread::sleep_for(chrono::seconds(1));

        // 查询目标病人前面还有几人
        int result = FindQueue(&one, target);
        if (result >= 0)
            cout << "前方剩余 " << result << " 人\n";
        else
            cout << "队列中已无该病人\n";
    }

    cout << "程序结束\n";
    return 0;
}