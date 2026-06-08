#include "utils.h"
#include <stdlib.h>
#include <windows.h>

/*
    使用 Windows 高精度计时器，单位为毫秒 ms。
    原来的 clock() 对很短的运行时间不够敏感，
    贪心算法太快时容易显示为 0。
*/
double getTimeMs()
{
    LARGE_INTEGER frequency;
    LARGE_INTEGER counter;

    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);

    return (double)counter.QuadPart * 1000.0 / (double)frequency.QuadPart;
}

void generateRandomArray(int arr[], int n, int maxValue)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand() % maxValue;
    }
}

void copyArray(int src[], int dst[], int n)
{
    for (int i = 0; i < n; i++)
    {
        dst[i] = src[i];
    }
}