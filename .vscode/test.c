#define __USE_MINGW_ANSI_STDIO 1
#include <stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<windows.h>
#include<ctype.h>
#include<math.h>
#include<assert.h>
int main()
{
    // char arr[][32] = {'a','b','c'};
    // char* words[64];
    // int counts[64] = {0};
    // words[0] = arr[0];
    // counts[0]++;
    // arr[1][0] = 'd';
    // arr[1][1] = 'e';
    // arr[1][2] = 'f';
    // words[1] = arr[1];
    // counts[1]++;
    // printf("%s %s\n",words[0],words[1]);
    // printf("%d %d\n",counts[0],counts[1]);
    // //单词录入的问题解决
    // //怎么解决重复单词的问题
    // arr[2][0] = 'd';
    // arr[2][1] = 'e';
    // arr[2][2] = 'f';   
    // //循环全对比
    // for(int i = 0;i < 2;i++)
    // {
    //     if(words[i] == arr[2])
    //     {
    //         counts[i]++;
    //     }
    //     else
    //     {
    //         words[2] = arr[2];
    //         counts[2]++;
    //     }
    // }
    // printf("%s %d\n",words[2],counts[2]);
    // char arr[10][100];
    // int r = scanf("%s",arr[0]);
    // printf("%s %d\n",arr,r);
    // printf("%c %c %c",arr[0][0],arr[0][1],arr[0][2]);
   int ch;
    int arr[32];
    int num;
    scanf("%d",&num);
    while((ch = getchar()) != EOF && ch != '\n') ;
    int pin = num_read(arr,num);
    if(pin == -1)
    {
        return 0;
    }
    for(int i = 0;i < num;i++)
    {
        printf("%d ",arr[i]);
    }
    return 0;
}
int num_read(int arr[32],int r)
{
    int ch;
    int sum = 0;
    int num = 0;
    ch = getchar();
    do
    {
        sum = 0;
        if(ch == EOF)
        {
            return -1;
        }
        while(ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n')
        {
            ch = getchar();
        }
        if((ch < '0' || ch > '9') && ch != '\n' && ch != ' ' && ch != '\r' && ch != '\t')
        {
            printf("请输入整数\n");
            //清空缓冲区
            while(ch != '\n' && ch != EOF)
            {
                ch = getchar();
            }
            continue;
        }
        while(ch == ' ' || ch == '\t' || ch == '\r')
        {
            ch = getchar();
        }
        while(ch >= '0' && ch <= '9')
        {
            sum += ch - '0';
            sum *= 10;
            ch = getchar();
        }
        sum /= 10;
        if((ch < '0' || ch > '9') && ch != '\n' && ch != ' ' && ch != '\r' && ch != '\t')
        {
            printf("请输入整数\n");
            //清空缓冲区
            while(ch != '\n' && ch != EOF)
            {
                ch = getchar();
            }
            continue;
        }
        arr[num] = sum;
        num++;
    }while(num < r);
    return 0;
}