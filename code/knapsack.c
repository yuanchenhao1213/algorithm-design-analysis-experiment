#include "knapsack.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

/*
    0-1 背包实验模块：
    1. 动态规划法
    2. 贪心法
    3. 蛮力法
    4. 回溯法

    说明：
    1. CSV 表头和内容使用中文；
    2. 每个 CSV 文件开头写入 UTF-8 BOM，减少 Excel 中文乱码；
    3. 运行时间保留 6 位小数；
    4. 贪心法重复运行 20 次取平均，避免时间显示为 0。
*/

typedef struct
{
    int id;
    int weight;
    double value;
    double ratio;
} Item;

typedef struct
{
    double totalValue;
    int totalWeight;
    double timeMs;
    long long memoryBytes;
} Result;

void writeUtf8BomForKnapsack(FILE *fp)
{
    fprintf(fp, "\xEF\xBB\xBF");
}

/* =======================
   生成背包物品
   ======================= */

void generateItems(Item items[], int n)
{
    for (int i = 0; i < n; i++)
    {
        items[i].id = i + 1;
        items[i].weight = rand() % 100 + 1;
        items[i].value = (rand() % 90001 + 10000) / 100.0;
        items[i].ratio = items[i].value / items[i].weight;
    }
}

/* =======================
   保存 1000 个物品数据
   ======================= */

void saveItems1000(Item items[], int n)
{
    FILE *fp = fopen("data/knapsack_1000_items.csv", "w");

    if (fp == NULL)
    {
        printf("无法创建 data/knapsack_1000_items.csv\n");
        return;
    }

    writeUtf8BomForKnapsack(fp);
    fprintf(fp, "物品编号,物品重量,物品价值\n");

    int limit = n < 1000 ? n : 1000;

    for (int i = 0; i < limit; i++)
    {
        fprintf(fp, "%d,%d,%.2f\n",
                items[i].id,
                items[i].weight,
                items[i].value);
    }

    fclose(fp);

    printf("已生成 data/knapsack_1000_items.csv\n");
}

/* =======================
   动态规划法
   ======================= */

Result knapsackDP(Item items[], int n, int capacity)
{
    Result result;
    result.totalValue = 0;
    result.totalWeight = -1;
    result.timeMs = 0;
    result.memoryBytes = 0;

    double start = getTimeMs();

    double *dp = (double *)calloc(capacity + 1, sizeof(double));

    if (dp == NULL)
    {
        printf("动态规划数组申请失败，C=%d\n", capacity);
        return result;
    }

    for (int i = 0; i < n; i++)
    {
        for (int c = capacity; c >= items[i].weight; c--)
        {
            double newValue = dp[c - items[i].weight] + items[i].value;

            if (newValue > dp[c])
            {
                dp[c] = newValue;
            }
        }
    }

    result.totalValue = dp[capacity];
    result.totalWeight = -1;
    result.memoryBytes = (long long)(capacity + 1) * sizeof(double);

    double end = getTimeMs();
    result.timeMs = end - start;

    free(dp);

    return result;
}

/* =======================
   贪心法
   按价值重量比从大到小选择
   ======================= */

int compareRatioDesc(const void *a, const void *b)
{
    Item *x = (Item *)a;
    Item *y = (Item *)b;

    if (x->ratio < y->ratio)
    {
        return 1;
    }
    else if (x->ratio > y->ratio)
    {
        return -1;
    }
    else
    {
        return 0;
    }
}

Result knapsackGreedy(Item items[], int n, int capacity)
{
    Result result;
    result.totalValue = 0;
    result.totalWeight = 0;
    result.timeMs = 0;
    result.memoryBytes = 0;

    Item *copy = (Item *)malloc(sizeof(Item) * n);

    if (copy == NULL)
    {
        printf("贪心法数组申请失败\n");
        return result;
    }

    for (int i = 0; i < n; i++)
    {
        copy[i] = items[i];
    }

    double start = getTimeMs();

    qsort(copy, n, sizeof(Item), compareRatioDesc);

    int currentWeight = 0;
    double currentValue = 0;

    for (int i = 0; i < n; i++)
    {
        if (currentWeight + copy[i].weight <= capacity)
        {
            currentWeight += copy[i].weight;
            currentValue += copy[i].value;
        }
    }

    double end = getTimeMs();

    result.totalValue = currentValue;
    result.totalWeight = currentWeight;
    result.timeMs = end - start;
    result.memoryBytes = (long long)n * sizeof(Item);

    free(copy);

    return result;
}

/* =======================
   蛮力法
   只适合小规模验证
   ======================= */

Result knapsackBruteForce(Item items[], int n, int capacity)
{
    Result result;
    result.totalValue = 0;
    result.totalWeight = 0;
    result.timeMs = 0;
    result.memoryBytes = 0;

    double start = getTimeMs();

    long long totalStates = 1LL << n;

    for (long long state = 0; state < totalStates; state++)
    {
        int weightSum = 0;
        double valueSum = 0;

        for (int i = 0; i < n; i++)
        {
            if (state & (1LL << i))
            {
                weightSum += items[i].weight;
                valueSum += items[i].value;
            }
        }

        if (weightSum <= capacity && valueSum > result.totalValue)
        {
            result.totalValue = valueSum;
            result.totalWeight = weightSum;
        }
    }

    double end = getTimeMs();
    result.timeMs = end - start;

    return result;
}

/* =======================
   回溯法
   只适合小规模验证
   ======================= */

double bestValue;
int bestWeight;

void backtrackCore(Item items[],
                   int n,
                   int capacity,
                   int index,
                   int currentWeight,
                   double currentValue)
{
    if (index == n)
    {
        if (currentWeight <= capacity && currentValue > bestValue)
        {
            bestValue = currentValue;
            bestWeight = currentWeight;
        }

        return;
    }

    if (currentWeight + items[index].weight <= capacity)
    {
        backtrackCore(items,
                      n,
                      capacity,
                      index + 1,
                      currentWeight + items[index].weight,
                      currentValue + items[index].value);
    }

    backtrackCore(items,
                  n,
                  capacity,
                  index + 1,
                  currentWeight,
                  currentValue);
}

Result knapsackBacktracking(Item items[], int n, int capacity)
{
    Result result;
    result.totalValue = 0;
    result.totalWeight = 0;
    result.timeMs = 0;
    result.memoryBytes = 0;

    bestValue = 0;
    bestWeight = 0;

    double start = getTimeMs();

    backtrackCore(items, n, capacity, 0, 0, 0);

    double end = getTimeMs();

    result.totalValue = bestValue;
    result.totalWeight = bestWeight;
    result.timeMs = end - start;
    result.memoryBytes = (long long)n * sizeof(Item);

    return result;
}

/* =======================
   背包实验主函数
   ======================= */

void runKnapsackExperiment()
{
    printf("\n========== 0-1 背包实验开始 ==========\n");

    int nList[] = {
        1000, 2000, 3000, 4000, 5000,
        6000, 7000, 8000, 9000, 10000,
        20000, 40000, 80000, 160000, 320000};

    int cList[] = {10000, 100000, 1000000};

    int nCount = sizeof(nList) / sizeof(nList[0]);
    int cCount = sizeof(cList) / sizeof(cList[0]);

    FILE *fp = fopen("data/knapsack_result.csv", "w");

    if (fp == NULL)
    {
        printf("无法创建 data/knapsack_result.csv\n");
        return;
    }

    writeUtf8BomForKnapsack(fp);
    fprintf(fp, "物品数量n,背包容量C,算法,总价值,总重量,运行时间ms,占用空间bytes,备注\n");

    for (int i = 0; i < nCount; i++)
    {
        int n = nList[i];

        Item *items = (Item *)malloc(sizeof(Item) * n);

        if (items == NULL)
        {
            printf("物品数组申请失败，n=%d\n", n);
            continue;
        }

        generateItems(items, n);

        if (n == 1000)
        {
            saveItems1000(items, n);
        }

        for (int j = 0; j < cCount; j++)
        {
            int capacity = cList[j];

            printf("正在测试背包：n=%d, C=%d\n", n, capacity);

            /*
                贪心法运行较快，重复运行 20 次取平均时间，
                这样 TimeMs 不容易显示为 0。
            */
            Result greedy;
            double greedyTotalTime = 0.0;
            int repeatTimes = 20;

            for (int r = 0; r < repeatTimes; r++)
            {
                greedy = knapsackGreedy(items, n, capacity);
                greedyTotalTime += greedy.timeMs;
            }

            greedy.timeMs = greedyTotalTime / repeatTimes;

            fprintf(fp, "%d,%d,贪心法,%.2f,%d,%.6f,%lld,%s\n",
                    n,
                    capacity,
                    greedy.totalValue,
                    greedy.totalWeight,
                    greedy.timeMs,
                    greedy.memoryBytes,
                    "按价值重量比选择，不保证最优解");

            /*
                动态规划法复杂度为 O(nC)。
                规模太大时直接运行会非常慢，因此设置一个上限。
            */
            if ((long long)n * capacity <= 200000000LL)
            {
                Result dp = knapsackDP(items, n, capacity);

                fprintf(fp, "%d,%d,动态规划法,%.2f,%d,%.6f,%lld,%s\n",
                        n,
                        capacity,
                        dp.totalValue,
                        dp.totalWeight,
                        dp.timeMs,
                        dp.memoryBytes,
                        "一维数组优化，能够得到最优值");
            }
            else
            {
                fprintf(fp, "%d,%d,动态规划法,0,0,0.000000,0,%s\n",
                        n,
                        capacity,
                        "规模过大，运行时间过长，实验中跳过");
            }

            fprintf(fp, "%d,%d,蛮力法,0,0,0.000000,0,%s\n",
                    n,
                    capacity,
                    "n过大，2^n级复杂度，实际不可运行");

            fprintf(fp, "%d,%d,回溯法,0,0,0.000000,0,%s\n",
                    n,
                    capacity,
                    "n过大，最坏情况下为指数级，实际不可运行");
        }

        free(items);
    }

    fclose(fp);

    printf("已生成 data/knapsack_result.csv\n");
    printf("========== 0-1 背包实验结束 ==========\n");
}