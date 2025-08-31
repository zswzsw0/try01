#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<windows.h>
#include<conio.h>
void go(int x, int y);//跳转到指定坐标 
void box(int x, int y, int w, int h);//按照规定打印边框 
void color(int color);//初始选择界面颜色的设置 
void clear(int x, int y, int w, int h);//清除一定范围内的字符 
char playername[100];


void drawRLView();
typedef struct USERS {
    char name[30];
    int password;
} User;

#define PLAYER 10//这里修改支持储存的最大用户数 
void drawRLView() {
   A:
    User player[PLAYER];
    int Flag=0;
    system("cls");
    box(30, 6, 54, 20);
    go(32, 10); printf("请输入账号：");
    go(32, 11); printf("请输入密码(纯数字)：");
    go(45, 10); scanf_s("%29s", &player[0].name,(unsigned)sizeof(player[0].name));
    go(52, 11); scanf_s("%d", &player[0].password);
   
    
    FILE* fp = fopen("user.txt", "a+");
    // 重置文件指针到开头，准备读取
    rewind(fp);
    // 读取前5条记录
    for (int i = 1; i <= PLAYER; i++) {
        fscanf_s(fp, "%29s %d", &player[i].name, (unsigned)sizeof(player[i].name), &player[i].password);
    }
    for (int i = 1; i <= PLAYER; i++)
    {
        if (strcmp(player[0].name, player[i].name) == 0 && player[0].password == player[i].password) {
            Flag = 1;
            break;
        }
        else if (strcmp(player[0].name, player[i].name) == 0 && player[0].password != player[i].password) {
            Flag = 2;
            break;
        }
            
    }
    if (Flag == 1) {
        go(32, 32); printf("登陆成功\n");
        memcpy(playername, player[0].name, sizeof(playername));
        printf("%29s", playername);
    }
    else if (Flag == 0) {
        go(32, 32); printf("未注册账号,注册成功 ");
  
        fprintf(fp, "\n%s %d",player[0].name, player[0].password);
    }
    else if (Flag == 2) {
        go(32, 32); printf("密码输入错误，按任意键重新输入 "); _getch();
        goto A;
    }

    
    fclose(fp);
    fp = NULL;


}

int main() {
    drawRLView();
    return 0;
}




void go(int x, int y)
{
    COORD c;
    c.X = x - 1;
    c.Y = y - 1;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}


//打印边框
void box(int x, int y, int w, int h)
{
    //左竖线
    for (int i = 0; i < h; i++) {
        go(x, y + i);
        putchar('#');
    }
    //右竖线
    for (int i = 0; i < h; i++) {
        go(x + w - 1, y + i);
        putchar('#');
    }
    //上横线
    go(x, y);
    for (int i = 0; i < w; i++) {
        putchar('#');
    }
    //下横线
    go(x, y + h - 1);
    for (int i = 0; i < w; i++) {
        putchar('#');
    }

    //光标挪到其它位置  避免后面的输出覆盖这里的打印
    go(x + w, y + h + 1);

}
void color(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void clear(int x, int y, int w, int h)
{
    for (int i = 0; i < h; i++) {
        go(x, y + i);
        for (int j = 0; j < w; j++) putchar(' ');
    }
}