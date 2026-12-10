#include <random>
#include <algorithm>
#include <functional>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <windows.h>
using namespace std;

const int minsize = 10;

struct Stack
{
    int a[minsize];
    int top;                    // 语义：指向栈顶元素下标，空栈为 -1
};

// 栈判空（只读，const 引用）
bool IsEmptyStack(const Stack &one)
{
    return one.top == -1;
}

// 初始化栈，给前五个位置填随机数
void CreatStack(Stack &one)
{
    one.top = -1;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 20);
    for (int i = 0; i < minsize / 2; i++)
    {
        one.a[++one.top] = dist(gen);   // 先挪后写
    }
}

// 进栈（栈要改 → 引用；item 只读 → 值）
void InStack(Stack &one, int item)
{
    if (one.top + 1 < minsize)
        one.a[++one.top] = item;
    else
        cout << "栈已满\n";
}

// 出栈（返回弹出的值；栈空返回 -1 并提示）
int OutStack(Stack &one)
{
    if (IsEmptyStack(one))
    {
        cout << "栈空，无法出栈\n";
        return -1;
    }
    int e = one.a[one.top];         // 先取栈顶
    one.top--;                      // 再挪指针
    return e;
}

// 查找栈内元素（只读）
bool FindStack(const Stack &one, int item)
{
    for (int i = 0; i <= one.top; i++)
        if (one.a[i] == item)
            return true;
    return false;
}

// 遍历打印栈内值（只读）
void CoutStack(const Stack &one)
{
    if (IsEmptyStack(one))
    {
        cout << "（空栈）\n";
        return;
    }
    for (int i = 0; i <= one.top; i++)
        cout << one.a[i] << " ";
    cout << "\n";
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    Stack one;
    one.top = -1;                   // 先给合法初值，再判空

    if (IsEmptyStack(one))
        cout << "栈为空\n";
    else
        cout << "栈不为空\n";

    // 初始化栈
    CreatStack(one);
    if (one.top != -1)
        cout << "初始化栈完成\n";
    CoutStack(one);

    // 进栈
    int item = 0;
    cout << "请输入进栈的值：";
    cin >> item;
    InStack(one, item);
    CoutStack(one);

    // 出栈（先校验 rank，再逐个弹出）
    int rank = 0;
    cout << "栈内元素有:\n";
    CoutStack(one);

    while (true)
    {
        cout << "请问想出几位栈？";
        cin >> rank;
        if (rank >= 0 && rank <= one.top + 1)
            break;
        cout << "超出栈内元素数量，请重新输入\n";
    }

    for (int i = 0; i < rank; i++)
        cout << "弹出：" << OutStack(one) << "\n";

    CoutStack(one);
    return 0;
}