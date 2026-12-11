/* 题 10　词频统计器
 * 读入行数与若干行英文文本，用 getchar 逐字符扫描拆词，
 * 单词统一小写、最多 64 个不重复词、单词最长 31 字母，
 * 用“指针数组 + 平行数组”保存，最后按下标 qsort：
 *   次数从多到少；次数相同按字典序从小到大
 */
#include <stdio.h>
#include <stdlib.h>

#define MAXW   64
#define MAXLEN 31

static char  pool[MAXW][MAXLEN + 1];   /* 单词内容存放区（替代 malloc） */
static char *words[MAXW];              /* 指针数组：指向 pool 里的每一格 */
static int   counts[MAXW];

/* 自己判断字母、自己转小写，不依赖 <ctype.h> */
static int is_letter(int c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static int to_lower(int c)
{
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}

/* 替代 strcmp：返回 0 表示相等 */
static int str_compare(const char *a, const char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return (unsigned char)*a - (unsigned char)*b;
}

/* 排序的是“下标数组”，比较函数通过下标去查 counts 和 words */
static int cmp_idx(const void *pa, const void *pb)
{
    int i = *(const int *)pa;
    int j = *(const int *)pb;

    if (counts[i] != counts[j])
        return counts[j] - counts[i];          /* 次数多的在前 */
    return str_compare(words[i], words[j]);    /* 次数相同按字典序 */
}

int main(void)
{
    int n = 0;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    int  nw = 0;        /* 已收录的不重复词数 */
    int  len = 0;       /* 当前正在攒的单词长度 */
    int  c;

    /* 行数之后的内容一律当文本扫描：字母攒词，其它字符当分隔符 */
    while ((c = getchar()) != EOF) {
        if (is_letter(c)) {
            if (len < MAXLEN) pool[nw][len++] = (char)to_lower(c);
        } else if (len > 0) {
            pool[nw][len] = '\0';

            int found = -1;
            for (int i = 0; i < nw; i++)
                if (str_compare(words[i], pool[nw]) == 0) { found = i; break; }

            if (found >= 0) {
                counts[found]++;
            } else if (nw < MAXW) {
                words[nw] = pool[nw];
                counts[nw] = 1;
                nw++;
            }
            len = 0;
        }
    }

    /* 文件末尾没有分隔符时，最后一个词也要收 */
    if (len > 0 && nw < MAXW) {
        pool[nw][len] = '\0';

        int found = -1;
        for (int i = 0; i < nw; i++)
            if (str_compare(words[i], pool[nw]) == 0) { found = i; break; }

        if (found >= 0) {
            counts[found]++;
        } else {
            words[nw] = pool[nw];
            counts[nw] = 1;
            nw++;
        }
    }

    int idx[MAXW];
    for (int i = 0; i < nw; i++) idx[i] = i;
    qsort(idx, (size_t)nw, sizeof idx[0], cmp_idx);

    for (int i = 0; i < nw; i++)
        printf("%s %d\n", words[idx[i]], counts[idx[i]]);

    return 0;
}