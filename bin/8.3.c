#include<stdio.h>
#include<windows.h>

// 传入坐标, 将光标移动到指定坐标
void go(int x, int y)
{
    COORD c;
    c.X = x - 1;
    c.Y = y - 1;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

//使用案例
//清理指定矩形区域 矩形左上角坐标(x,y)  矩形宽w高h
void clear(int x, int y, int w, int h)
{
    for (int i = 0; i < h; i++) {
        go(x, y + i);
        for (int j = 0; j < w; j++) putchar(' ');
    }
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
void setPrintColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
int main() {
    int userChoose = 0;
    while (1) {
        // ----------------- 打印界面 -----------------
        go(60, 3);
        printf("大     富     翁");

        if (userChoose == 0) setPrintColor(0x6f);
        go(64, 6);
        printf("开始游戏");
        if (userChoose == 0) setPrintColor(0x0f);

        if (userChoose == 1) setPrintColor(0x6f);
        go(65, 9);
        printf("排行榜");
        if (userChoose == 1) setPrintColor(0x0f);

        if (userChoose == 2) setPrintColor(0x6f);
        go(64, 12);
        printf("游戏设置");
        if (userChoose == 2) setPrintColor(0x0f);

        if (userChoose == 3) setPrintColor(0x6f);
        go(64, 15);
        printf("退出游戏");
        if (userChoose == 3) setPrintColor(0x0f);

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
                //choosePlayer(); 调用游戏界面函数
                break;
            case 1:
                // 调用排行榜界面函数
                break;
            case 2:
                // 调用设置界面函数
                break;
            case 3:
                exit(0);
                break;
            }
            clear(3, 2, 36, 20);
            break;
        }
    }
    return 0;
}