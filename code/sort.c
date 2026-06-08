#include "sort.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

/*
    排序实验模块：
    1. 冒泡排序
    2. 归并排序
    3. 快速排序
    4. 统计比较次数
    5. 记录递归子问题规模
*/

long long bubbleCompareCount = 0;
long long mergeCompareCount = 0;
long long quickCompareCount = 0;

FILE *mergeScaleFile = NULL;
FILE *quickScaleFile = NULL;

void swapInt(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* =======================
   冒泡排序
   ======================= */

void bubbleSort(int arr[], int n)
{
    bubbleCompareCount = 0;

    for (int i = 0; i < n - 1; i++)
    {
        int flag = 0;

        for (int j = 0; j < n - 1 - i; j++)
        {
            bubbleCompareCount++;

            if (arr[j] > arr[j + 1])
            {
                swapInt(&arr[j], &arr[j + 1]);
                flag = 1;
            }
        }

        if (flag == 0)
        {
            break;
        }
    }
}

/* =======================
   归并排序
   ======================= */

void merge(int arr[], int left, int mid, int right, int temp[])
{
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        mergeCompareCount++;

        if (arr[i] <= arr[j])
        {
            temp[k++] = arr[i++];
        }
        else
        {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid)
    {
        temp[k++] = arr[i++];
    }

    while (j <= right)
    {
        temp[k++] = arr[j++];
    }

    for (i = left; i <= right; i++)
    {
        arr[i] = temp[i];
    }
}

void mergeSortCore(int arr[], int left, int right, int temp[])
{
    int size = right - left + 1;

    if (mergeScaleFile != NULL)
    {
        fprintf(mergeScaleFile, "%d\n", size);
    }

    if (left >= right)
    {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSortCore(arr, left, mid, temp);
    mergeSortCore(arr, mid + 1, right, temp);
    merge(arr, left, mid, right, temp);
}

void mergeSort(int arr[], int n)
{
    mergeCompareCount = 0;

    int *temp = (int *)malloc(sizeof(int) * n);

    if (temp == NULL)
    {
        printf("归并排序临时数组申请失败！\n");
        return;
    }

    mergeSortCore(arr, 0, n - 1, temp);

    free(temp);
}

/* =======================
   快速排序
   ======================= */

int partition(int arr[], int left, int right)
{
    int pivot = arr[left];
    int i = left;
    int j = right;

    while (i < j)
    {
        while (i < j)
        {
            quickCompareCount++;

            if (arr[j] < pivot)
            {
                break;
            }

            j--;
        }

        if (i < j)
        {
            arr[i++] = arr[j];
        }

        while (i < j)
        {
            quickCompareCount++;

            if (arr[i] > pivot)
            {
                break;
            }

            i++;
        }

        if (i < j)
        {
            arr[j--] = arr[i];
        }
    }

    arr[i] = pivot;

    return i;
}

void quickSortCore(int arr[], int left, int right)
{
    int size = right - left + 1;

    if (quickScaleFile != NULL && size > 0)
    {
        fprintf(quickScaleFile, "%d\n", size);
    }

    if (left >= right)
    {
        return;
    }

    int pivotIndex = partition(arr, left, right);

    quickSortCore(arr, left, pivotIndex - 1);
    quickSortCore(arr, pivotIndex + 1, right);
}

void quickSort(int arr[], int n)
{
    quickCompareCount = 0;
    quickSortCore(arr, 0, n - 1);
}

/* =======================
   100 个随机数两次测试
   ======================= */

void testSort100()
{
    FILE *fp = fopen("data/sort_100_result.csv", "w");

    if (fp == NULL)
    {
        printf("无法创建 data/sort_100_result.csv\n");
        return;
    }

    fprintf(fp, "测试编号,随机数数据,冒泡排序比较次数,归并排序比较次数,快速排序比较次数\n");

    for (int test = 1; test <= 2; test++)
    {
        int n = 100;

        int arr[100];
        int a1[100];
        int a2[100];
        int a3[100];

        generateRandomArray(arr, n, 100000);

        copyArray(arr, a1, n);
        copyArray(arr, a2, n);
        copyArray(arr, a3, n);

        bubbleSort(a1, n);
        long long bubbleCount = bubbleCompareCount;

        mergeScaleFile = NULL;
        mergeSort(a2, n);
        long long mergeCount = mergeCompareCount;

        quickScaleFile = NULL;
        quickSort(a3, n);
        long long quickCount = quickCompareCount;

        fprintf(fp, "%d,\"", test);

        for (int i = 0; i < n; i++)
        {
            fprintf(fp, "%d", arr[i]);

            if (i != n - 1)
            {
                fprintf(fp, " ");
            }
        }

        fprintf(fp, "\",%lld,%lld,%lld\n",
                bubbleCount,
                mergeCount,
                quickCount);
    }

    fclose(fp);

    printf("已生成 data/sort_100_result.csv\n");
}

/* =======================
   不同规模排序测试
   ======================= */

void testSortScale()
{
    int sizes[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    int sizeCount = sizeof(sizes) / sizeof(sizes[0]);

    FILE *fp = fopen("data/sort_scale_result.csv", "w");

    if (fp == NULL)
    {
        printf("无法创建 data/sort_scale_result.csv\n");
        return;
    }

    fprintf(fp, "数据规模n,冒泡排序比较次数,归并排序比较次数,快速排序比较次数\n");

    for (int i = 0; i < sizeCount; i++)
    {
        int n = sizes[i];

        int *arr = (int *)malloc(sizeof(int) * n);
        int *a1 = (int *)malloc(sizeof(int) * n);
        int *a2 = (int *)malloc(sizeof(int) * n);
        int *a3 = (int *)malloc(sizeof(int) * n);

        if (arr == NULL || a1 == NULL || a2 == NULL || a3 == NULL)
        {
            printf("数组申请失败，n=%d\n", n);
            return;
        }

        generateRandomArray(arr, n, 1000000);

        copyArray(arr, a1, n);
        copyArray(arr, a2, n);
        copyArray(arr, a3, n);

        long long bubbleCount = -1;

        /*
            n=100000 时冒泡排序太慢，因此跳过。
            报告中说明 O(n^2) 在大规模下开销过高。
        */
        if (n <= 10000)
        {
            bubbleSort(a1, n);
            bubbleCount = bubbleCompareCount;
        }

        char mergeFileName[100];
        sprintf(mergeFileName, "data/merge_subproblem_%d.csv", n);

        mergeScaleFile = fopen(mergeFileName, "w");
        fprintf(mergeScaleFile, "归并排序子问题规模\n");
        mergeSort(a2, n);
        fclose(mergeScaleFile);
        mergeScaleFile = NULL;

        char quickFileName[100];
        sprintf(quickFileName, "data/quick_subproblem_%d.csv", n);

        quickScaleFile = fopen(quickFileName, "w");
        fprintf(quickScaleFile, "快速排序子问题规模\n");
        quickSort(a3, n);
        fclose(quickScaleFile);
        quickScaleFile = NULL;

        fprintf(fp, "%d,%lld,%lld,%lld\n",
                n,
                bubbleCount,
                mergeCompareCount,
                quickCompareCount);

        printf("排序规模 n=%d 测试完成\n", n);

        free(arr);
        free(a1);
        free(a2);
        free(a3);
    }

    fclose(fp);

    printf("已生成 data/sort_scale_result.csv\n");
}

void runSortExperiment()
{
    printf("\n========== 排序实验开始 ==========\n");

    testSort100();
    testSortScale();

    printf("========== 排序实验结束 ==========\n");
}