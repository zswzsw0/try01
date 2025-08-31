#include<stdio.h>
#include<windows.h>
#include<stdlib.h>
#include<conio.h>
#define MAP 50//控制地图最大尺寸 

char playername[100] = {0};

int px=2, py=1,x,y, p[MAP][MAP] = { 0 }, map[MAP][MAP] = {0},sum=0,flag=0,mm=1,step=0;
char player = '@';
//x,y,p反映角色坐标 map用于打印地图 sum用来记录技能数 flag用来判定技能是否正在被使用 ,mm表示正在使用的地图标号 ,step用于记录步数
void set();
void mapset();//地图初始化
void go();//跳转到指定坐标 
void box();//按照规定打印边框 
void color();//初始选择界面颜色的设置 
void game();//游戏主界面(游戏地图打印)
void home();//展示游戏主页
void clear();//清除一定范围内的字符 
void setjineng();//技能的生成
void dojineng();//技能的执行
void waiguan();//角色外观控制函数 
void mapchange();//地图更改界面
void drawRLView();
typedef struct USERS {
    char name[30];
    int password;
} User;

#define PLAYER 10//这里修改支持储存的最大用户数 
void drawRLView() {
A:
    User player[PLAYER];
    int Flag = 0;
    system("cls");
    box(30, 6, 54, 20);
    go(32, 10); printf("请输入账号：");
    go(32, 11); printf("请输入密码(纯数字)：");
    go(45, 10); scanf_s("%29s", &player[0].name, (unsigned)sizeof(player[0].name));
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
        go(32, 32); printf("登陆成功");
        memcpy(playername, player[0].name, sizeof(playername));
        home();
    }
    else if (Flag == 0) {
        go(32, 32); printf("未注册账号,注册成功 ");

        fprintf(fp, "\n%s %d", player[0].name, player[0].password);
    }
    else if (Flag == 2) {
        go(32, 32); printf("密码输入错误，按任意键重新输入 "); _getch();
        goto A;
    }


    fclose(fp);
    fp = NULL;


}

void mapchange() {
AA://标记点，用于程序的跳转
    int userChoose = 0, aa = 0;
    while (aa == 0) {//下面代码参考了小组文档里面控制台的应用
        go(60, 3);
        printf("地图更换（上下移动光标选择地图，确认后按回车 ）%d",mm);

        if (userChoose == 0) color(0x6f);
        go(64, 6);
        printf("1");
        if (userChoose == 0) color(0x0f);

        if (userChoose == 1) color(0x6f);
        go(64, 9);
        printf("2");
        if (userChoose == 1) color(0x0f);

        if (userChoose == 2) color(0x6f);
        go(64, 12);
        printf("3(此地图还未完工)");
        if (userChoose == 2) color(0x0f);

        if (userChoose == 3) color(0x6f);
        go(64, 15);
        printf("返回上一界面");
        if (userChoose == 3) color(0x0f);

        // ---------------- 接收用户输入 --------------
        char input = _getch();
        // -------------判断是方向上下还是回车------------
        switch (input) {
        case 'w':
            userChoose -= 1;
            if (userChoose == -1) userChoose = 3;
            break;
        case 's':
            userChoose = (userChoose + 1) % 4;
            break;
        case '\r':
            clear(3, 2, 80, 20);
            switch (userChoose) {
            case 0:
                mm=1;
                goto AA;//该命令使程序跳转到标记点 
                aa = 1;
                break;
            case 1:
                mm=2;
                goto AA;
                aa = 1;
                break;
            case 2:
                mm=3;
                goto AA;
                aa = 1;
                break;
            case 3:
                home();//返回主界面 
                aa = 1;
                break;
            }
            clear(3, 2, 36, 20);
            break;
        }
    }
}
void waiguan() {
    AA://标记点，用于程序的跳转
    int userChoose = 0, aa = 0;
    while (aa == 0) {//下面代码参考了小组文档里面控制台的应用
        go(60, 3);
        printf("角色外观（上下移动光标选择角色的外观，确认后按回车 ）%c",player);

        if (userChoose == 0) color(0x6f);
        go(64, 6);
        printf("@");
        if (userChoose == 0) color(0x0f);

        if (userChoose == 1) color(0x6f);
        go(64, 9);
        printf("$");
        if (userChoose == 1) color(0x0f);

        if (userChoose == 2) color(0x6f);
        go(64, 12);
        printf("&");
        if (userChoose == 2) color(0x0f);

        if (userChoose == 3) color(0x6f);
        go(64, 15);
        printf("返回上一界面");
        if (userChoose == 3) color(0x0f);

        // ---------------- 接收用户输入 --------------
        char input = _getch();
        // -------------判断是方向上下还是回车------------
        switch (input) {
        case 'w':
            userChoose -= 1;
            if (userChoose == -1) userChoose = 3;
            break;
        case 's':
            userChoose = (userChoose + 1) % 4;
            break;
        case '\r':
            clear(3, 2, 80, 20);
            switch (userChoose) {
            case 0:
                player = '@';
                goto AA;//该命令使程序跳转到标记点 
                aa = 1;
                break;
            case 1:
                player = '$';
                goto AA;
                aa = 1;
                break;
            case 2:
                player = '&';
                goto AA;
                aa = 1;
                break;
            case 3:
                home();//返回主界面 
                aa = 1;
                break;
            }
            clear(3, 2, 36, 20);
            break;
        }
    }
}
void set() {
    system("cls");
    int userChoose = 0,aa=0;
    while (aa == 0) {//下面代码参考了小组文档里面控制台的应用
        go(60, 3);
        printf("设       置");

        if (userChoose == 0) color(0x6f);
        go(59, 6);
        printf("改变角色外观");
        if (userChoose == 0) color(0x0f);

        if (userChoose == 1) color(0x6f);
        go(59, 9);
        printf("更改地图");
        if (userChoose == 1) color(0x0f);

        if (userChoose == 2) color(0x6f);
        go(59, 12);
        printf("暂未开发2");
        if (userChoose == 2) color(0x0f);

        if (userChoose == 3) color(0x6f);
        go(59, 15);
        printf("返回上一界面");
        if (userChoose == 3) color(0x0f);

        // ---------------- 接收用户输入 --------------
        char input = _getch();
        // -------------判断是方向上下还是回车------------
        switch (input) {
        case 'w':
            userChoose -= 1;
            if (userChoose == -1) userChoose = 3;
            break;
        case 's':
            userChoose = (userChoose + 1) % 4;
            break;
        case '\r':
            clear(3, 2, 80, 20);
            switch (userChoose) {
            case 0:
                //调用角色外观更改界面
                waiguan();
                aa = 1;
                break;
            case 1:
                // 调用地图更改界面
                mapchange();
                aa = 1;
                break;
            case 2:
                // 调用   暂未开发2
                aa = 1;
                break;
            case 3:
                home();//返回主界面 
                aa = 1;
                break;
            }
            clear(3, 2, 36, 20);
            break;
        }
    }
}
void dojineng(int a,int b) {
    if (flag == 1 && sum != 0&&map[a][b]==1)
    {
        map[a][b] = 0;
        sum--;//技能被使用后其数值会减小 
        flag = 0;
    }
}
void setjineng() {
    srand((unsigned int)time(NULL));//生成随机种子 
    for (int i = 1; i <= 8; i++)
        for (int j = 1; j <= 10; j++)
        {
            if (map[i][j] == 0) {
                int ret=rand() % 10 + 1;//生成1到10的随机数 其中如果生成1 则在对应坐标生成一个技能 即概率为1/10    此处可以更改技能的刷新概率 
                if (ret == 1) {
                    go(j, i); 
                    printf("*");//*用来表示技能的放置  
                    map[i][j] = 2;//map的值为2用来标记该坐标上有技能 
                }
            }
           
        }
}
void mapset() {
    sum = 0;
    switch(mm){
    case 1:{
        int temp1[MAP][MAP] = { 0 };
        memcpy(p, temp1, sizeof(p));
        px = 2; py = 1;//起点的坐标 
        p[9][8] = 1;//终点的坐标
        int temp[MAP][MAP] = { {3,3,3,3,3,3,3,3,3,3,3},//这一块是用来生成地图的,0代表道路 1代表墙壁 第一行的1是用来防止在初始位置按了W导致向上移动，第一行和第一列的1 是用来占掉temp[0][]和temp[][0]且防止技能的使用导致角色移动到地图外面  
                            {3,1,0,1,1,1,1,1,1,1,3},//3是用来防止 技能的使用导致 角色离开 迷宫 
                            {3,1,0,1,1,1,1,0,0,0,3},//数组设置 的坐标轴原点是(0,0) 控制台的坐标轴原点是(1,1) 设置地图的时候需要注意 
                            {3,1,0,1,0,0,1,0,1,1,3},
                            {3,1,0,1,1,0,0,0,0,0,3},
                            {3,1,0,0,0,0,1,1,1,0,3},
                            {3,1,1,0,1,0,1,0,0,0,3},
                            {3,1,0,0,1,0,0,1,1,0,3},
                            {3,3,3,3,3,3,3,3,3,0,3}
        };
        memcpy(map, temp, sizeof(map));//二维数组全局初始化后不能在函数内再次初始化，所以我只能利用这个函数给map初始化了  
        break;
    }
    case 2: {
        int temp1[MAP][MAP] = { 0 };
        memcpy(p, temp1, sizeof(p));
        px = 2; py = 1;
        p[18][22] = 1;
        int temp[MAP][MAP] = {{3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3},
                            {3,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,3},
                            {3,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,3},
                            {3,1,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,3},
                            {3,1,0,1,1,0,0,0,0,0,0,1,0,1,1,1,1,0,1,3},
                            {3,1,0,1,1,0,1,1,1,1,1,1,0,1,1,1,1,0,1,3},
                            {3,1,0,1,1,0,1,1,1,1,1,1,0,1,1,1,1,0,1,3},
                            {3,1,0,1,1,0,1,1,1,1,1,1,0,1,1,1,1,0,1,3},
                            {3,1,0,0,0,0,0,0,1,1,1,1,0,0,0,0,1,0,1,3},
                            {3,1,0,1,1,1,1,0,1,1,1,1,0,1,1,0,0,0,0,3},
                            {3,1,0,1,1,1,1,0,1,1,1,1,0,1,1,0,1,0,1,3},
                            {3,1,0,1,1,1,1,0,1,1,1,1,0,1,1,0,1,0,1,3},
                            {3,1,0,1,1,1,1,0,1,1,1,1,0,1,1,0,0,0,1,3},
                            {3,1,0,1,1,1,1,0,1,1,1,1,0,1,1,0,1,0,1,3},
                            {3,1,0,1,1,1,1,0,1,1,1,1,0,1,1,0,1,0,1,3},
                            {3,1,0,1,1,1,1,0,0,0,0,0,0,0,0,0,1,0,1,3},
                            {3,1,0,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,3},
                            {3,1,0,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,3},
                            {3,1,0,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,3},
                            {3,1,0,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,3},
                            {3,1,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,3},
                            {3,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,3},
                            {3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,0,3}

        };
         memcpy(map, temp, sizeof(map));//二维数组全局初始化后不能在函数内再次初始化，所以我只能利用这个函数给map初始化了  
         break;
    }
    }//map[y轴,x轴]，因为二维数组的初始化方法导致此处的坐标弄反了 
   
  //下面的循环 通过枚举map来打印地图 
    for (int i = 1; i<MAP; i++)
        for (int j = 1; j <MAP; j++)
        {
            go(j, i);
            if (map[i][j] == 1||map[i][j]==3) {
                printf("#");
            }
            else if (map[i][j] == 0)
            {
                printf(" ");
            }
        }
    
}
void game() {
    int a;
    system("cls");
    mapset();
    setjineng();
    go(px,py);
    printf("%c",player);
    while (p[x][y] != 1) {
        char input = _getch();//下面的switch是用来控制角色移动的，以及判定墙和道路 
        switch (input) {
        case 'w': {
            dojineng(y - 1, x);
            if (map[y-1][x] == 0|| map[y - 1][x] == 2) {
                if (map[y - 1][x] == 2) { sum++; map[y -1][x] = 0; }//判定技能的拾取 
                go(1, 25); step++; printf("技能数量(点击数字1使用技能，目前技能的作用为删去下一步移动时遇到的墙壁 )：%d\n已走步数%d", sum, step);
                go(x, y);
                printf(" ");
                y--;
                go(x, y); printf("%c", player); 
                break;
            }
            else if (map[y-1][x] == 1 || map[y - 1][x] == 3) break;
        }
        case 's': {
            dojineng(y + 1, x);
            if (map[y+1][x] == 0 || map[y+1][x] == 2) {
                if (map[y + 1][x] == 2) {
                    sum++; map[y + 1][x] =0;
                }
                go(1, 25); step++; printf("技能数量(点击数字1使用技能，目前技能的作用为删去下一步移动时遇到的墙壁 )：%d\n已走步数%d", sum, step);
                go(x, y);
                printf(" ");
                y++;
                go(x, y); printf("%c", player); 
                break;
            }
            
            else if (map[y + 1][x] == 1||map[y+1][x]==3) break;
        }
        case 'a': {
            dojineng(y, x - 1);
            if (map[y][x-1] == 0 ||map[y][x-1] == 2) {
                if (map[y][x - 1] == 2) { sum++; map[y ][x-1] = 0; }
                go(1, 25); step++; printf("技能数量(点击数字1使用技能，目前技能的作用为删去下一步移动时遇到的墙壁 )：%d\n已走步数%d", sum, step);
                go(x, y);
                printf(" ");
                x--;
                go(x, y); printf("%c", player); 
                break;
            }
            
            else if (map[y][x-1] == 1 || map[y][x-1] == 3) break;
        }
        case 'd': {
            dojineng(y, x + 1);
            if (map[y][x+1] == 0|| map[y ][x+1] == 2) {
                if (map[y][x + 1] == 2) { sum++; map[y ][x+1] = 0; }
                go(1, 25); step++; printf("技能数量(点击数字1使用技能，目前技能的作用为删去下一步移动时遇到的墙壁 )：%d\n已走步数%d",sum,step);
                go(x, y);
                printf(" ");
                x++;
                go(x, y); printf("%c", player); 
                break;
            }
     
            else if (map[y][x+1] == 1 || map[y ][x+1] == 3) break;
        }
        case '1':flag = 1; break;
        }
   
    
    }
    clear(1, 25, 100, 28);
    go(1, 25);
    printf("游戏胜利\n已走步数%d\n",step);
    step = 0;
    system("pause");//用于暂停程序
    home();
}
void home() {

    system("cls");
    x = px; y = py;
    int userChoose = 0;
    int aa = 0;//用于脱离下面的while循环
        // ----------------- 打印界面 -----------------
     while(aa==0){//下面代码参考了小组文档里面控制台的应用
       go(60, 3);
        printf("走     迷     宫");

        if (userChoose == 0) color(0x6f);
        go(64, 6);
        printf("开始游戏");
        if (userChoose == 0) color(0x0f);

        if (userChoose == 1) color(0x6f);
        go(65, 9);
        printf("排行榜");
        if (userChoose == 1) color(0x0f);

        if (userChoose == 2) color(0x6f);
        go(64, 12);
        printf("游戏设置");
        if (userChoose == 2) color(0x0f);

        if (userChoose == 3) color(0x6f);
        go(64, 15);
        printf("退出游戏");
        if (userChoose == 3) color(0x0f);

        // ---------------- 接收用户输入 --------------
        char input = _getch();
        // -------------判断是方向上下还是回车------------
        switch (input) {
        case 'w':
            userChoose -= 1;
            if (userChoose == -1) userChoose = 3;
            break;
        case 's':
            userChoose = (userChoose + 1) % 4;
            break;
        case '\r':
            clear(3, 2, 80, 20);
            switch (userChoose) {
            case 0:
                //调用游戏界面函数
                game();
                aa = 1;
                break;
            case 1:
                // 调用排行榜界面函数
                break;
            case 2:
                // 调用设置界面函数
                set();
                aa = 1;
                break;
            case 3:
                exit(0);
                break;
            }
            clear(3, 2, 36, 20);
            break;
        }
    }
}
int main() {
    drawRLView();
    return 0;
}

// 传入坐标, 将光标移动到指定坐标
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