#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "sort.h"
#include "knapsack.h"

/*
    主程序：
    负责调用排序实验和 0-1 背包实验。
*/

int main()
{
    srand((unsigned int)time(NULL));

    printf("====================================\n");
    printf("算法设计与分析实验程序\n");
    printf("====================================\n");

    runSortExperiment();

    runKnapsackExperiment();

    printf("\n全部实验完成！\n");
    printf("请查看 data 文件夹中的 csv 数据文件。\n");

    return 0;
}