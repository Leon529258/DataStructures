
#include <stdio.h>
#include "SeqList.h"

int main(void)
{
    SeqList list;

    if (!InitList(&list, 10)) {
        printf("初始化失败！\n");
        return 1;
    }

    int choice, i, e, result;

    while (1) {
        printf("\n===== 顺序表测试菜单 =====\n");
        printf("1. 插入元素\n");
        printf("2. 删除元素\n");
        printf("3. 获取指定位置元素\n");
        printf("4. 查找指定元素\n");
        printf("5. 打印顺序表\n");
        printf("6. 查看长度和容量\n");
        printf("0. 退出程序\n");
        printf("请选择：");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
        case 1:
            printf("请输入插入位置和元素值：");
            scanf("%d %d", &i, &e);

            result = ListInsert(&list, i, e);
            printf(result ? "插入成功！\n" : "插入失败！\n");
            break;

        case 2:
            printf("请输入删除位置：");
            scanf("%d", &i);

            result = ListDelete(&list, i, &e);

            if (result)
                printf("删除成功，删除元素：%d\n", e);
            else
                printf("删除失败！\n");
            break;

        case 3:
            printf("请输入查询位置：");
            scanf("%d", &i);

            result = GetElem(&list, i, &e);

            if (result)
                printf("该位置的元素是：%d\n", e);
            else
                printf("查询失败！\n");
            break;

        case 4:
            printf("请输入要查找的元素：");
            scanf("%d", &e);

            result = LocateElem(&list, e);

            if (result)
                printf("元素位于第 %d 个位置。\n", result);
            else
                printf("未找到该元素！\n");
            break;

        case 5:
            PrintList(&list);
            break;

        case 6:
            printf("当前长度：%d\n", list.length);
            printf("当前容量：%d\n", list.capacity);
            break;

        case 0:
            DestroyList(&list);
            printf("顺序表已销毁，程序退出。\n");
            return 0;

        default:
            printf("无效选项！\n");
            break;
        }
    }

    DestroyList(&list);
    return 0;
}
