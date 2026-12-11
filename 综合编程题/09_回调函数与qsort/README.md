# 题 09　回调函数与 qsort

## 题目要点
1. 用标准库 `qsort` 排一个 `int` 数组和一个二维字符数组（每行一个字符串）。
2. 自己实现 `my_qsort(void *base, size_t n, size_t sz, int (*cmp)(const void*, const void*))`：
   冒泡框架 + 回调比较 + 按字节交换。
3. 输出与题面逐字节一致（含冒号后的对齐空格）。

## 文件
- `题09_回调与qsort.c`　完整解答

## 正确输出
```
qsort 整数:   1 2 3 5 7 9
qsort 字符串: apple banana cherry
my_qsort:     1 2 3 5 7 9
```

## 关键点
- 回调签名必须是 `int (*)(const void *, const void *)`，不是 `const int *`。
- `sz` 是“一个元素多大”：`int` 用 `sizeof(int)`，字符串行用 `sizeof(arr2[0])`。
- `void *` 不能做算术，先 `char *p = (char *)base;` 再 `p + j * sz`。
- 比较只返回符号：`(x > y) - (x < y)`，不要 `a - b`（会溢出）。
- 字符串用 `strcmp` 比内容，不比地址。

## 踩过的坑（详见错题本）
坑 01 形参类型 · 坑 02 sz 用错 · 坑 03 用整数比字符串 · 坑 05 void* 算术 ·
坑 06 下一个元素是 +sz · 坑 07 比较要放内层 · 坑 08 swap 偏移 · 坑 10 输出格式