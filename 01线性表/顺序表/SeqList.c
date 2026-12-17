
#include <stdio.h>
#include <stdlib.h>
#include "SeqList.h"

int InitList(SeqList *L, int size)
{
    if (L == NULL || size <= 0)
        return 0;

    L->data = (int *)malloc(sizeof(int) * size);

    if (L->data == NULL)
        return 0;

    L->length = 0;
    L->capacity = size;

    return 1;
}

void DestroyList(SeqList *L)
{
    if (L == NULL)
        return;

    free(L->data);
    L->data = NULL;
    L->length = 0;
    L->capacity = 0;
}

int ListInsert(SeqList *L, int i, int e)
{
    if (L == NULL || L->data == NULL ||
        i < 1 || i > L->length + 1)
        return 0;

    // 扩容
    if (L->length == L->capacity) {
        int newCapacity = L->capacity * 2;
        int *temp = (int *)realloc(
            L->data, sizeof(int) * newCapacity
        );

        if (temp == NULL)
            return 0;

        L->data = temp;
        L->capacity = newCapacity;
    }

    // 后移元素
    for (int j = L->length; j >= i; j--)
        L->data[j] = L->data[j - 1];

    L->data[i - 1] = e;
    L->length++;

    return 1;
}

int ListDelete(SeqList *L, int i, int *e)
{
    if (L == NULL || L->data == NULL || e == NULL ||
        i < 1 || i > L->length)
        return 0;

    *e = L->data[i - 1];

    // 前移元素
    for (int j = i; j < L->length; j++)
        L->data[j - 1] = L->data[j];

    L->length--;

    return 1;
}

int GetElem(const SeqList *L, int i, int *e)
{
    if (L == NULL || L->data == NULL || e == NULL ||
        i < 1 || i > L->length)
        return 0;

    *e = L->data[i - 1];

    return 1;
}

int LocateElem(const SeqList *L, int e)
{
    if (L == NULL || L->data == NULL)
        return 0;

    for (int i = 0; i < L->length; i++) {
        if (L->data[i] == e)
            return i + 1;
    }

    return 0;
}

void PrintList(const SeqList *L)
{
    if (L == NULL || L->data == NULL) {
        printf("顺序表尚未初始化。\n");
        return;
    }

    if (L->length == 0) {
        printf("顺序表为空。\n");
        return;
    }

    for (int i = 0; i < L->length; i++)
        printf("%d ", L->data[i]);

    printf("\n");
}
