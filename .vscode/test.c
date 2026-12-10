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
    char arr[64][32] = {'a','b','c'};
    char* words[64];
    words[0] = arr[0];
    // arr[0] = 'd';
    // arr[1] = 'e';
    // arr[2] = 'f';
    // *words[1] = *arr;
    printf("%s",words[0]);
    return 0;
}