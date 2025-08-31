#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<windows.h>
#define PLAYER 5

//char playername[100] = {'a','b','c','d'};
void phb();
void swap(int* a, int* b)
{
    int t = *a;
    *a = *b;
    *b = t;
}
typedef struct Ranks {//储存排行榜内的内容 
    int rank;
    char name[30];
    int fenshu;
} Rank;

void phb() {
    int n;
    Rank role[PLAYER];
    //memcpy(role[0].name, playername, sizeof(role[0].name));
    role[0].rank = 0;
    strcpy(role[0].name, "abcd");
    role[0].fenshu = 36;
    FILE* fp = fopen("phb.txt", "a+");
    // 重置文件指针到开头，准备读取
    rewind(fp);
    // 读取前3条记录
    for (int i = 1; i <PLAYER; i++) {
        fscanf_s(fp, "%d %29s %d", &role[i].rank, role[i].name, (unsigned)sizeof(role[i].name), &role[i].fenshu);
    }
    for (int i = 0; i <PLAYER; i++)
    {
        for (int j = 0; j <PLAYER; j++)
        {
            if (role[i].fenshu < role[j].fenshu&&role[i].rank>=1&& role[i].rank <= 100&& role[j].rank >= 1 && role[j].rank <= 100)
            {
                swap(&role[i].fenshu, &role[j].fenshu);
                swap(&role[i].name, &role[j].name);
            }
        }
    }

    // 打印读取的数据
    for (int i = 1; i <PLAYER&& role[i].rank >= 1 && role[i].rank <= 100; i++) {
        printf("%d %s %d\n", role[i].rank, role[i].name, role[i].fenshu);
    }

    fclose(fp);
    fp = NULL;

}
int main() {
    //printf("%29s", playername);
   phb();
    return 0;
}