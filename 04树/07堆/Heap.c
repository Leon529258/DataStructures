typedef struct {
    int data[100];
    int size; // 当前堆里的元素个数
} MaxHeap;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void siftUp(MaxHeap*h,int index)
{
    while(index>0)
    {
        int parent=(index-1)/2;
        if(h->data[index]>h->data[parent])
        {
            swap(&h->data[index],&h->data[parent]);
            index=parent;
        }else{
            break;
        }
    }
}

void siftDown(MaxHeap*h,int index)
{
    while(2*index+1<h->size)
    {
        int left=2*index+1;
        int right=2*index+2;
        int largest=left;

        if(right<h->size&&h->data[right]>h->data[left])
        {
            largest=right;
        }

        if(h->data[index]>=h->data[largest])
        {
            break;
        }

        swap(&h->data[index],&h->data[largest]);
        index=largest;
    }
}

void initHeap(MaxHeap*h)
{
    h->size=0;
}

void push(MaxHeap*h,int val)
{
    if(h->size>=100)
    {
        printf("堆满了\n");
        return;
    }
    h->data[h->size]=val;
    siftUp(h,h->size);
    h->size++;
}

int pop(MaxHeap*h)
{
    if(h->size<=0)
    {
        printf("堆空了\n");
        return -1;
    }
    int maxVal=h->data[0];
    h->data[0]=h->data[h->size-1];
    h->size--;
    siftDown(h,0);
    return maxVal;
}

void buildHeap(MaxHeap*h,int arr[],int n)
{
    for(int i=0;i<n;i++)
    {
        h->data[i]=arr[i];
    }
    h->size=n;
    for(int i=h->size/2-1;i>=0;i--)
    {
        siftDown(h,i);
    }
}

 void siftDownArr(int arr[], int size, int index) {
    while (2 * index + 1 < size) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = left;

        if (right < size && arr[right] > arr[left]) {
            largest = right;
        }
        if (arr[index] >= arr[largest]) {
            break;
        }
        swap(&arr[index], &arr[largest]);
        index = largest;
    }
}

void heapSort(int arr[], int n) {
    // 1. 原地建大顶堆
    for (int i = n / 2 - 1; i >= 0; i--) {
        siftDownArr(arr, n, i);
    }

    // 2. 逐个把最大值换到末尾，然后缩小堆范围继续下沉
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);     // 最大值归位到 arr[i]
        siftDownArr(arr, i, 0);     // 注意：这里传的是 i，代表新的有效 size
    }
}

