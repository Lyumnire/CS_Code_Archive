#include <stdio.h>
#include "conio.h"

//方向键和特殊键的虚键码
#define UPCURSOR     38
#define LEFTCURSOR   37
#define RIGHTCURSOR  39
#define DOWNCURSOR   40
#define ESCKey       27

//屏幕尺寸
#define SCREENWIDTH  80
#define SCREENHEIGHT 25

//更新光标位置
void UpdateCursor(int *x , int *y , WORD vKey){
	switch (vKey) {
	case LEFTCURSOR:
		//向左移动
		*x = (*x - 1 + SCREENWIDTH) % SCREENWIDTH;
		break;
	case RIGHTCURSOR:
		//向右
		*x = (*x + 1) % SCREENWIDTH ;
		break;
	case UPCURSOR:
		//向上
		*y = (*y - 1 + SCREENHEIGHT) % SCREENHEIGHT;
		break;
	case DOWNCURSOR:
		//向下
		*y = (*y + 1) % SCREENHEIGHT ;
		break ;
	}
}

//光标漫游主函数
void CursorRoaming(){
	int x = 0;
	int y = 0;
	KeyValueStru key ;
	clrscr();
	
	while(1){
		key = kbhit();
		
		if(key.VKey == ESCKey){
			break;
		}
		
		UpdateCursor(&x,&y,key.VKey);
		
		gotoxy(x,y);
	}
	
}

signed main(){
	clrscr();
	
	CursorRoaming();
	
	clrscr();
	
	return 0;
}
