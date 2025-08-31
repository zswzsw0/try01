#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<windows.h>
#include<conio.h>
void go(int x, int y);//跳转到指定坐标 
void box(int x, int y, int w, int h);//按照规定打印边框 
void color(int color);//初始选择界面颜色的设置 
void clear(int x, int y, int w, int h);//清除一定范围内的字符 
char playername[100];
#define PLAYER 10//这里修改支持储存的最大用户数 

typedef struct {
    int rank;//排名
    char name[50];
    int score;
}PreviousUser;


PreviousUser role[PLAYER];

void getScore();
void getScore() {
    

        int n;
       
        FILE* fp = fopen("score.txt", "a+");
        // 重置文件指针到开头，准备读取
        rewind(fp);
        // 读取记录
        for (int i = 1; i <= PLAYER; i++) {
            fscanf_s(fp, "%d %29s %d", &role[i].rank, role[i].name, (unsigned)sizeof(role[i].name), &role[i].score);
        }

        fclose(fp);
        fp = NULL;
}


int main() {
    return 0;
}