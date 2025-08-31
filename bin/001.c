#include<stdio.h>
#include<windows.h>
#include<stdlib.h>
void go(int x, int y)
{
    COORD c;
    c.X = x - 1;
    c.Y = y - 1;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

int main(){
    int map[50][50] = { 0 };
    int temp[50][50] = { {3,3,3,3,3,3,3,3,3,3,3},//这一块是用来生成地图的,0代表道路 1代表墙壁 第一行的1是用来防止在初始位置按了W导致向上移动，第一行和第一列的1 是用来占掉temp[0][]和temp[][0]且防止技能的使用导致角色移动到地图外面  
                           {3,1,0,1,1,1,1,1,1,1,3},
                           {3,1,0,1,1,1,1,0,0,0,3},
                           {3,1,0,1,0,0,1,0,1,1,3},
                           {3,1,0,1,1,0,0,0,0,0,3},
                           {3,1,0,0,0,0,1,1,1,0,3},
                           {3,1,1,0,1,0,1,0,0,0,3},
                           {3,1,0,0,1,0,0,1,1,0,3},
                           {3,3,3,3,3,3,3,3,3,0,3}
    };

    memcpy(map, temp, sizeof(map));
    for (int i = 1; i <50; i++)
        for (int j = 1; j <50; j++)
        {
            go(j, i);
            if (map[i][j] == 1 || map[i][j] == 3) {
                printf("#");
            }
            else if (map[i][j] == 0)
            {
                printf(" ");
            }
        }
    go(1, 10); printf("123\n");
    system("pause");
    return 0;
}