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
//    int ch;
//     int arr[32];
//     int num;
//     scanf("%d",&num);
//     while((ch = getchar()) != EOF && ch != '\n') ;
//     int pin = num_read(arr,num);
//     if(pin == -1)
//     {
//         return 0;
//     }
//     for(int i = 0;i < num;i++)
//     {
//         printf("%d ",arr[i]);
//     }
    // int arr[3][5] = {{1,2,3,4,5},{2,3,4,5,6},{3,4,5,6,7}};
    // int (*p)[5] = arr;
    // int a = 0;
    // int* p = &a;
    // scanf("%d",p);
    // printf("%d\n",a);
    //     char alpha[26];
    // for(int i = 0;i < 26;i++)
    // {
    //     alpha[i] = 'a' + i;
    //     printf("%c ",alpha[i]);
    // }
    return 0;
}
