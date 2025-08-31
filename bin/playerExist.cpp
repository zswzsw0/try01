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


typedef struct USERS {
    char name[30];
    int password;
} User;
int playerExist(const char* name, int password);

int playerExist(const char* name,int password) {
   User player[PLAYER];
   int Flag = 0;
   memcpy(player[0].name, name,sizeof(player[0].name));
   player[0].password = password;
   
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
            Flag = 1;//账号密码均符合要求 登陆成功
            break;
        }
        else if (strcmp(player[0].name, player[i].name) == 0 && player[0].password != player[i].password) {
            Flag = 2;//账号存在,密码输入错误,重新返回登录界面 
            break;
        }

    }


    if(Flag==0) fprintf(fp, "\n%s %d", player[0].name, player[0].password);// Flag的值为0   表示   未注册账号,注册成功，并将其填写的账号密码存入文件 
    
    fclose(fp);
    fp = NULL;

    return Flag;
    /*
        Flag的值为1   表示   账号密码均符合要求 登陆成功
        Flag的值为0   表示   未注册账号,注册成功，并将其填写的账号密码存入文件 
        Flag的值为2   表示   账号存在,密码输入错误,重新返回登录界面 
    
    
    */

}