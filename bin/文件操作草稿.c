#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<windows.h>
#define PLAYER 10
void swap(int * a, int * b)
{
    int t = *a;
    *a = *b;
    *b = t;
}
void swap_str(char* s1, char* s2)
{
    char tmp[100];
    memcpy(tmp, s1,sizeof(tmp));//这个函数相当于字符串之间的“赋值” 
    memcpy(s1, s2, sizeof(s1));
    memcpy(s2, tmp, sizeof(s2));
}
typedef struct Ranks {//储存排行榜内的内容 
    int rank;
    char name[30];
    int fenshu;
} Rank;

int main() {
    int n,i;
    Rank role[PLAYER+1];
    role[0].rank = 0;
    strcpy(role[0].name , "userii");
    role[0].fenshu = 56;
    FILE* fp = fopen("aa.txt", "a+");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }
    // 重置文件指针到开头，准备读取
    rewind(fp);
    // 读取记录
    for ( i = 1; i < PLAYER; i++) {
       if ( fscanf_s(fp, "%d %29s %d", &role[i].rank, role[i].name, (unsigned)sizeof(role[i].name), &role[i].fenshu)!=3) {
            break;
        }
    }
   n = i;
    role[n].rank = n;
    
    
    
    memcpy(role[n].name, role[0].name, sizeof(role[n].name));
    role[n].fenshu = role[0].fenshu;

   
    
    
    for (int i = 1; i < n; i++)
    {
        if (strcmp(role[n].name, role[i].name) == 0) {
            role[n].rank = 0;
            role[i].fenshu = role[n].fenshu;

        }
    }
    for (int i = 1; i < PLAYER; i++)
    {
        for (int j = 1; j < i; j++)
        {
            if (role[i].fenshu >=role[j].fenshu&&role[i].rank!=0&&role[j].rank!=0)
            {
                swap(&role[i].fenshu, &role[j].fenshu);
                swap_str(&role[i].name,&role[j].name);
                
            }
        }
    }
    
    // 打印读取的数据   这一段用来检测输入文件内的内容 
     for (int i = 1; i >= 1 && role[i].rank >= 1 && role[i].rank<PLAYER; i++) {
            printf("%d %s %d\n", role[i].rank, role[i].name, role[i].fenshu);
         }
     
    fclose(fp);
    fp = NULL;
   
  FILE* fq = fopen("aa.txt", "w");
    for (int i = 1; i >= 1 && role[i].rank >= 1 && role[i].rank < PLAYER; i++) {
        fprintf(fq,"%d %s %d\n", role[i].rank, role[i].name, role[i].fenshu);

    }
    fclose(fq);
    fq = NULL;
    return 0;
}