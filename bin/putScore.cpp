#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<windows.h>
#define PLAYER 10
void swap(int* a, int* b)
{
    int t = *a;
    *a = *b;
    *b = t;
}
void swap_str(char* s1, char* s2)
{
    char tmp[100];
    memcpy(tmp, s1, sizeof(tmp));//这个函数相当于字符串之间的“赋值” 
    memcpy(s1, s2, sizeof(s1));
    memcpy(s2, tmp, sizeof(s2));
}
typedef struct {
    
    int rank;
    char name[50];
    int score;
}PreviousUser;
PreviousUser role[PLAYER + 1];
void putScore() {
    int n, i;
    //这一段是用来测试数值的 从别的函数中得到的值直接放入 role[0]中就可以了 
    /*role[0].rank = 0;
    strcpy(role[0].name, "userii");
    role[0].score = 56;*/
    FILE* fp = fopen("score.txt", "a+");
    // 重置文件指针到开头，准备读取
    rewind(fp);
    // 读取记录
    for (i = 1; i < PLAYER; i++) {
        if (fscanf_s(fp, "%d %29s %d", &role[i].rank, role[i].name, (unsigned)sizeof(role[i].name), &role[i].score) != 3) {
            break;
        }
    }
    n = i;
    role[n].rank = n;
    memcpy(role[n].name, role[0].name, sizeof(role[n].name));
    role[n].score = role[0].score;
    for (int i = 1; i < n; i++)
    {
        if (strcmp(role[n].name, role[i].name) == 0) {
            role[n].rank = 0;
            role[i].score = role[n].score;

        }
    }
    for (int i = 1; i < PLAYER; i++)
    {
        for (int j = 1; j < i; j++)
        {
            if (role[i].score >= role[j].score && role[i].rank != 0 && role[j].rank != 0)
            {
                swap(&role[i].score, &role[j].score);
                swap_str(role[i].name, role[j].name);

            }
        }
    }
    // 打印读取的数据   这一段用来检测输入文件内的内容 
    /*for (int i = 1; i >= 1 && role[i].rank >= 1 && role[i].rank < PLAYER; i++) {
        printf("%d %s %d\n", role[i].rank, role[i].name, role[i].score);
    }*/
    fclose(fp);
    fp = NULL;
    FILE* fq = fopen("score.txt", "w");
    for (int i = 1; i >= 1 && role[i].rank >= 1 && role[i].rank < PLAYER; i++) {
        fprintf(fq, "%d %s %d\n", role[i].rank, role[i].name, role[i].score);

    }
    fclose(fq);
    fq = NULL;
}
int main() {
    putScore();
    return 0;
}