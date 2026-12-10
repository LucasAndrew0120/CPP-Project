#include <random>
#include <algorithm>
#include <functional>
#include <cstdio>
#include <cstdlib>
const int maxsize = 10;
struct Node
{
    int data;
    struct Node *next;
};
//malloc函数负责申请内存，返回一个地址指针，这里的(Node *)是强制类型转换
void CreatList(Node *&L, int a[], int n)
{
    Node *s;
    L = (Node *)malloc(sizeof(Node));
    L -> next = NULL;
    for (int i = 0; i < n; i++)
    {
        s = (Node *)malloc(sizeof(Node));
        s->data = a[i];
        s->next = L->next;
        L->next = s;
    }
}
int main()
{
    int a[maxsize] = {};
    int b[maxsize] = {};
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 20);
    for (int i = 0; i < maxsize; i++)
    {
        a[i] = dist(gen);
        b[i] = dist(gen);
    }
    std::sort(&a[0], &a[maxsize], std::greater<int>());
    std::sort(&b[0], &b[maxsize], std::greater<int>());

    Node *head1 = NULL;
    Node *head2 = NULL;
    int n = maxsize;
    CreatList(head1, a, n);
    CreatList(head2, b, n);
    for (Node *p = head1->next; p != NULL; p = p->next)
    {
        printf("%d ", p->data);
    }
    printf("\n");
    for (Node *p = head2->next; p != NULL; p = p->next)
    {
        printf("%d ", p->data);
    }

    Node *p = head1->next;
    Node *q = head2->next;
    int c[maxsize] = {};
    int cnt = 0;
    while (p != NULL && q != NULL)
    {
        if (p->data < q->data)
            p = p->next;
        else if (p->data > q->data)
            q = q->next;
        else
            c[cnt++] = p->data, p = p->next, q = q->next;
    }
    printf("\n");
    for (int i = 0; i < cnt; i++)
        printf("%d ", c[i]);
    printf("\n");
    return 0;

}