#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>

const int Maxsize = 10;

struct ArrayList
{
    int a[Maxsize];

} typedef al ;;

int main()
{

    al first1, first2;
    int *p = first1.a;
    int *q = first2.a;
    int *x = first1.a;
    int *y = first2.a;
    int *xEnd = first1.a + Maxsize;
    int *yEnd = first2.a + Maxsize;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 20);
    for (int i = 0; i < Maxsize; i++)
    {

        first1.a[i] = dist(gen);
        first2.a[i] = dist(gen);

    }
    for (int i = 0; i < Maxsize; i++)
    {
        printf("%d ", first1.a[i]);

    }
    printf("\n");
    for (int i = 0; i < Maxsize; i++)
    {
        printf("%d ", first2.a[i]);

    }
    printf("\n");
    std::sort(first1.a, first1.a + Maxsize);
    for (int i = 0; i < Maxsize; i++)
    {
        printf("%d ", first1.a[i]);
    }
    printf("\n");
    std::sort(first2.a, first2.a + Maxsize);
    for (int i = 0; i < Maxsize; i++)
    {
        printf("%d ", first2.a[i]);
    }
    int cnt = 0;
    int b[Maxsize] = {};
    for (int i = 0; i < Maxsize; i++)
    {

        q = first2.a;
        for (int j = 0; j < Maxsize; j++)
        {
            if (*p == *q)
            {
                b[cnt++] = *p;
                break;
            }
            q++;
        }
        p++;
    }
    printf("\n");
    for (int i = 0; i < cnt; i++)
    {
        printf("%d ", b[i]);
    }
    //双指针实现交集，相较于嵌套循环，时间复杂度更小（检测更少），也不会出现交集内有重复元素
    int c[Maxsize] = {};
    cnt = 0;
    while (x < xEnd && y < yEnd)
    {
        if (*x < *y)
            ++x;
        else if (*x > *y)
            ++y;
        else c[cnt++] = *x, ++x, ++y;
    }
    printf("\n");
    for (int i = 0; i < cnt; i++)
    {
        printf("%d ", c[i]);
    }
    return 0;

}



