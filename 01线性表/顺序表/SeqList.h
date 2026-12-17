
#ifndef SEQLIST_H
#define SEQLIST_H

typedef struct {
    int *data;
    int length;
    int capacity;
} SeqList;

// 初始化与销毁
int InitList(SeqList *L, int size);
void DestroyList(SeqList *L);

// 基本操作
int ListInsert(SeqList *L, int i, int e);
int ListDelete(SeqList *L, int i, int *e);
int GetElem(const SeqList *L, int i, int *e);
int LocateElem(const SeqList *L, int e);
void PrintList(const SeqList *L);

#endif
