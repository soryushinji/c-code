/* 题 09　回调函数与 qsort
 * 1) 用 qsort 排 int 数组和二维字符数组（每行一个字符串）
 * 2) 自己实现 my_qsort：冒泡框架 + 回调比较 + 按字节交换
 * 输出与题面逐字节一致
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 比较两个 int：只返回负/零/正，避免相减溢出 */
static int cmp_int(const void *p1, const void *p2)
{
    int x = *(const int *)p1;
    int y = *(const int *)p2;
    return (x > y) - (x < y);
}

/* 比较两个字符串：比内容，不比地址 */
static int cmp_str(const void *p1, const void *p2)
{
    return strcmp((const char *)p1, (const char *)p2);
}

/* 按字节交换，sz 是元素大小，所以对任何类型都通用 */
static void swap_bytes(void *p1, void *p2, size_t sz)
{
    unsigned char *a = (unsigned char *)p1;
    unsigned char *b = (unsigned char *)p2;
    for (size_t k = 0; k < sz; k++) {
        unsigned char t = a[k];
        a[k] = b[k];
        b[k] = t;
    }
}

/* 自己的 qsort：void* 不能做算术，先转 char*，再按 j*sz 定位元素 */
static void my_qsort(void *base, size_t n, size_t sz,
                     int (*cmp)(const void *, const void *))
{
    char *p = (char *)base;

    for (size_t i = 0; i + 1 < n; i++)
        for (size_t j = 0; j + 1 + i < n; j++)
            if (cmp(p + j * sz, p + (j + 1) * sz) > 0)
                swap_bytes(p + j * sz, p + (j + 1) * sz, sz);
}

int main(void)
{
    int  arr1[] = {5, 2, 9, 1, 7, 3};
    int  arr3[] = {5, 2, 9, 1, 7, 3};
    char arr2[3][7] = {"banana", "apple", "cherry"};

    size_t sz1 = sizeof(arr1) / sizeof(arr1[0]);
    size_t sz2 = sizeof(arr2) / sizeof(arr2[0]);

    qsort(arr1, sz1, sizeof(arr1[0]), cmp_int);
    printf("qsort 整数:   ");
    for (size_t i = 0; i < sz1; i++) printf("%d ", arr1[i]);
    printf("\n");

    qsort(arr2, sz2, sizeof(arr2[0]), cmp_str);
    printf("qsort 字符串: ");
    for (size_t i = 0; i < sz2; i++)
        printf("%s%s", arr2[i], i + 1 < sz2 ? " " : "");
    printf("\n");

    my_qsort(arr3, sz1, sizeof(arr3[0]), cmp_int);
    printf("my_qsort:     ");
    for (size_t i = 0; i < sz1; i++) printf("%d ", arr3[i]);
    printf("\n");

    return 0;
}