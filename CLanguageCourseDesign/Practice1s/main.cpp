#include <stdio.h>
#include <windows.h>
#include "conio.h"

// 方向键和特殊键的虚键码
#define UPCURSOR     38
#define LEFTCURSOR   37
#define RIGHTCURSOR  39
#define DOWNCURSOR   40
#define ESCKey       27

#define SCREENWIDTH  80
#define SCREENHEIGHT 25

//将每个按键的具体动作独立封装成函数
void LeftAction(int &x, int &y) { 
	x = (x - 1 + SCREENWIDTH) % SCREENWIDTH; 
}

void RightAction(int &x, int &y) { 
	x = (x + 1) % SCREENWIDTH; 
}

void UpAction(int &x, int &y) { 
	y = (y - 1 + SCREENHEIGHT) % SCREENHEIGHT; 
}

void DownAction(int &x, int &y) { 
	y = (y + 1) % SCREENHEIGHT; 
}

//定义跳转表结构体 
typedef struct JumpTableStru {
	int keyvalue;                // 键值
	void (*fun)(int &x, int &y); // 对应键的函数指针
} JumpTable;

//组织跳转表数据实例
JumpTable actionTable[] = {
	{LEFTCURSOR, LeftAction},
	{RIGHTCURSOR, RightAction},
	{UPCURSOR, UpAction},
	{DOWNCURSOR, DownAction}
};
// 计算跳转表中的元素个数
int tableSize = sizeof(actionTable) / sizeof(actionTable[0]);

//改进的光标漫游主控函数
void ImprovedCursorRoaming() {
	int x = 0;
	int y = 0;
	KeyValueStru key;
	
	clrscr();
	gotoxy(x, y);
	
	while(1) {
		key = kbhit(); // 读键
		
		if(key.VKey == ESCKey) {
			break;
		}
		
		//根据虚键值扫描跳转表，如存在，则执行对应函数
		for(int i = 0; i < tableSize; i++) {
			if(key.VKey == actionTable[i].keyvalue) {
				// 通过函数指针直接调用对应的处理函数
				actionTable[i].fun(x, y); 
				gotoxy(x, y);
				break; // 找到对应键并执行后，跳出查找循环
			}
		}
	}
}

signed main() {
	clrscr();

	ImprovedCursorRoaming();
	
	clrscr();

	return 0;
}
