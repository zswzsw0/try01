
#include<conio.h>
#include<stdio.h>
#include<windows.h>
// 传入坐标, 将光标移动到指定坐标
void gotoXY(int x, int y)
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
        gotoXY(x, y + i);
        for (int j = 0; j < w; j++) putchar(' ');
    }
}

//打印边框
void printBox(int x, int y, int w, int h)
{
    //左竖线
    for (int i = 0; i < h; i++) {
        gotoXY(x, y + i);
        putchar('#');
    }
    //右竖线
    for (int i = 0; i < h; i++) {
        gotoXY(x + w - 1, y + i);
        putchar('#');
    }
    //上横线
    gotoXY(x, y);
    for (int i = 0; i < w; i++) {
        putchar('#');
    }
    //下横线
    gotoXY(x, y + h - 1);
    for (int i = 0; i < w; i++) {
        putchar('#');
    }

    //光标挪到其它位置  避免后面的输出覆盖这里的打印
    gotoXY(x + w, y + h + 1);

}
void setPrintColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
/*
	整理需求文档
	菜单界面:
		ws移动光标 回车选中

		展示: 开始游戏 排行榜 设置 退出游戏

		如果选中开始游戏 进入游戏界面

	游戏界面:
		展示游戏地图
		玩家可以wasd移动人物 按r重置 按空格弹出暂停菜单

	从入口函数开始搭建
*/


//--------------------------数据设计-------------------------------
/*
    下标含义: map[i][j] 表示坐标(i,j)的内容
    元素: 0空地 1墙 2箱子 3人 4目标点  5箱子+目标点 6人+目标点
*/
int map[10][10];

/*
    游戏关卡地图
    选中某关后 将对应的元素值 赋值给map
    比如选中第3关 将defaultMap[2]的内容 赋值给map
*/
int defaultMap[5][10][10];

//优化逻辑 存储玩家的坐标 避免每次移动时 都要遍历一遍地图找到玩家
int x, y;
//--------------------------数据设计-------------------------------
//--------------------------service-------------------------------
//service: 需要提供一个初始化函数 用于初始化全局变量
/*
    负责人: 熊大
    功能: 
        1. 根据level参数 初始化map
        2. 将defaultMap[level]的元素 赋值给map
		3. 初始化玩家坐标(x,y) 从map中寻找玩家位置
    参数: level 关卡编号
	返回值: void

*/
void init(int level);

//service : 需要提供一个移动函数
/*
    负责人: 虫二
    功能:
        通过方向 判断玩家前面是什么
            箱子/有箱子的目的地: 
                它的前面是什么:
                    箱子/墙/有箱子的目的地:
                        移动失败 返回0
                    空地/空目的地
                        移动玩家和箱子
                        返回1
            空地/空目的地:
                正常移动 
                返回1
            墙: 
                移动失败 
                返回0

    返回值:
        是否移动成功
        0表示移动失败
        1表示移动成功
*/
int move(char userInput);


//service : 需要提供一个胜利判断函数
/*
    负责人: .Hd
    功能: 
        判断地图中是否有单独的箱子 或者空目的地
            如果有 返回0
            如果没有 返回1
    参数: void
    返回值: 
        int: 表示是否胜利
            1游戏胜利
            0还没胜利
*/
int isWin();
//--------------------------service-------------------------------
//--------------------------view-------------------------------

/*
	负责人: 居士
	功能:
		1. 展示选项
			开始游戏 排行榜 设置 退出游戏
		2. 接受玩家输入
			ws: 移动光标
			回车: 选中
		3. 根据玩家输入执行相应操作
	参数: void
	返回值: void
*/
void menuView();


/*
    负责人: 李四
    功能:
        1. 初始化数据(通过level 将defaultMap[level]的元素 赋值给map)
            service: 需要提供一个初始化函数 用于初始化全局变量
        while(1){
            2. 打印游戏界面
                view
            3. 接受输入 判断输入的类型
                view
                移动(wasd):
                    判断玩家是否移动 如果能 则移动
                    service: 需要提供一个移动函数
                重置关卡(r):
                    初始化数据
                    continue;

                暂停界面(空格):
                    进入暂停界面
                    view: 需要有一个暂停界面
            4. 判断是否胜利
                service: 需要提供一个胜利判断函数
                如果胜利: 展示胜利界面
        }

*/
void gameView(int level);
//--------------------------view-------------------------------

int main() {
	// 调用菜单视图函数
	menuView();
	
	// 其他逻辑可以在这里添加
	return 0;
}

void menuView() {
    int userChoose = 0;
    while (1) {
        // ----------------- 打印界面 -----------------
        gotoXY(60, 3);
        printf("大     富     翁");

        if (userChoose == 0) setPrintColor(0x6f);
        gotoXY(64, 6);
        printf("开始游戏");
        if (userChoose == 0) setPrintColor(0x0f);

        if (userChoose == 1) setPrintColor(0x6f);
        gotoXY(65, 9);
        printf("排行榜");
        if (userChoose == 1) setPrintColor(0x0f);

        if (userChoose == 2) setPrintColor(0x6f);
        gotoXY(64, 12);
        printf("游戏设置");
        if (userChoose == 2) setPrintColor(0x0f);

        if (userChoose == 3) setPrintColor(0x6f);
        gotoXY(64, 15);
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
}