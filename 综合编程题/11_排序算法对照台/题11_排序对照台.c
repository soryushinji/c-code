/* 题 11　排序算法对照台
 * 同一组数据跑四种排序（冒泡/选择/插入/快速），统计关键字比较次数 cmp
 * 与交换/移动次数 swp，最后按固定格式打印对照表并用 is_sorted 校验。
 */
#include <stdio.h>

#define MAXN 32

int num_read(int arr[MAXN], int r);
int is_sorted(int *a, int num);

typedef void (*sort_fn)(int *a, int n, long *cmp, long *swp);
void bubble(int *a, int n, long *cmp, long *swp);
void selection(int *a, int n, long *cmp, long *swp);
void insertion(int *a, int n, long *cmp, long *swp);
void quick(int *a, int n, long *cmp, long *swp);

int main(void)
{
    int ch;
    int arr[MAXN] = {0};
    int num = 0;

    if (scanf("%d", &num) != 1 || num <= 0 || num > MAXN) return 0;
    while ((ch = getchar()) != EOF && ch != '\n') ;

    num = num_read(arr, num);      /* 用实际读到的个数，避免排未初始化元素 */
    if (num <= 0) return 0;

    /* 同一份原始数据复制 4 份，供四次排序各用一份 */
    int arr1[MAXN], arr2[MAXN], arr3[MAXN], arr4[MAXN];
    for (int i = 0; i < num; i++) {
        arr1[i] = arr[i];
        arr2[i] = arr[i];
        arr3[i] = arr[i];
        arr4[i] = arr[i];
    }

    int  *sarr[4] = {arr1, arr2, arr3, arr4};
    long  cmp[4] = {0};
    long  swp[4] = {0};
    sort_fn fns[4] = {bubble, selection, insertion, quick};
    const char *names[4] = {"bubble", "selection", "insertion", "quick"};

    for (int k = 0; k < 4; k++)
        fns[k](sarr[k], num, &cmp[k], &swp[k]);

    for (int k = 0; k < 4; k++)
        printf("%s: cmp=%ld swp=%ld sorted=%s\n",
               names[k], cmp[k], swp[k],
               is_sorted(sarr[k], num) ? "OK" : "FAIL");

    return 0;
}

/* 读 n 个整数；返回实际读到的个数，0 表示一个都没读到 */
int num_read(int arr[MAXN], int r)
{
    int ch, sum, num = 0;

    for (;;) {
        ch = getchar();
        while (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') ch = getchar();

        if (ch == EOF) break;                    /* EOF 是正常结束，不是非法输入 */
        if (ch < '0' || ch > '9') {              /* 其它字符：跳过这一行 */
            while (ch != '\n' && ch != EOF) ch = getchar();
            continue;
        }

        sum = 0;
        while (ch >= '0' && ch <= '9') {
            sum = sum * 10 + (ch - '0');
            ch = getchar();
        }

        if (num < r) arr[num++] = sum;
        if (num >= r) break;

        if (ch == EOF) break;                    /* 最后一个数字后直接结束 */
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            while (ch != '\n' && ch != EOF) ch = getchar();
        }
    }
    return num;
}

/* 冒泡：整趟没有交换就提前结束 */
void bubble(int *a, int n, long *cmp, long *swp)
{
    for (int i = 0; i + 1 < n; i++) {
        int swapped = 0;

        for (int j = 0; j < n - 1 - i; j++) {
            (*cmp)++;                            /* 每次比较都计数 */
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
                (*swp)++;
                swapped = 1;
            }
        }

        if (!swapped) break;
    }
}

/* 选择：先找最小值下标，一轮最多交换一次 */
void selection(int *a, int n, long *cmp, long *swp)
{
    for (int i = 0; i + 1 < n; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            (*cmp)++;
            if (a[j] < a[min]) min = j;
        }

        if (min != i) {
            int t = a[i];
            a[i] = a[min];
            a[min] = t;
            (*swp)++;
        }
    }
}

/* 插入：key 存起来，比它大的右移一格，最后统一写回 */
void insertion(int *a, int n, long *cmp, long *swp)
{
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= 0) {
            (*cmp)++;                            /* 含最后“停下来”的那次比较 */
            if (a[j] > key) {
                a[j + 1] = a[j];
                (*swp)++;
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;                          /* j 可能是 -1，正好是 a[0] */
    }
}

/* 快速：挖坑填数，基准取最左边，右填坑后动 i，左填坑后动 j */
void quick(int *a, int n, long *cmp, long *swp)
{
    if (n <= 1) return;                          /* 0 或 1 个元素，直接返回 */

    int pivot = a[0];
    int i = 0;
    int j = n - 1;

    while (i < j) {
        while (i < j) {                          /* 右指针找比基准小的 */
            (*cmp)++;
            if (a[j] >= pivot) j--;
            else break;
        }
        if (i < j) {
            a[i] = a[j];
            (*swp)++;
            i++;
        }

        while (i < j) {                          /* 左指针找比基准大的 */
            (*cmp)++;
            if (a[i] <= pivot) i++;
            else break;
        }
        if (i < j) {
            a[j] = a[i];
            (*swp)++;
            j--;
        }
    }

    a[i] = pivot;                                /* 基准归位，不计 swp */

    quick(a, i, cmp, swp);                       /* 左段：i 个 */
    quick(a + i + 1, n - i - 1, cmp, swp);       /* 右段：n-i-1 个 */
}

/* 非递减校验：出现逆序就失败 */
int is_sorted(int *a, int num)
{
    for (int i = 1; i < num; i++)
        if (a[i] < a[i - 1]) return 0;
    return 1;
}