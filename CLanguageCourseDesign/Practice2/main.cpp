#include <stdio.h>
#include <windows.h>
#include "conio.h"

#define ENTERKEY 13

// 模块1：显示方框的一行
void ShowALineOfBox(int x, int y, int width, const char* boxChars, int color1, int color2) {
	gotoxy(x, y);
	
	//左侧边框字符
	textattr(color1);
	printf("%c", boxChars[0]);
	
	//中间填充字符
	textattr(color2);
	for (int i = 0; i < width - 2; i++) {
		printf("%c", boxChars[1]);
	}
	
	//右侧边框字符
	textattr(color1);
	printf("%c", boxChars[2]);
}

// 模块2：显示完整的方框 
void ShowBox(int x1, int y1, int x2, int y2, const char* boxStr, int color1, int color2) {
	int width = x2 - x1 + 1;
	int height = y2 - y1 + 1;
	
	char topChars[4] = {boxStr[0], boxStr[1], boxStr[2], '\0'};
	char midChars[4] = {boxStr[3], boxStr[4], boxStr[5], '\0'};
	char botChars[4] = {boxStr[6], boxStr[7], boxStr[8], '\0'};
	
	//第一行：上边框color1
	ShowALineOfBox(x1, y1, width, topChars, color1, color1);
	
	//中间行：左边框用 color1，中间填充用 color2
	for (int i = 1; i < height - 1; i++) {
		ShowALineOfBox(x1, y1 + i, width, midChars, color1, color2);
	}
	
	//最后一行：下边框color1
	ShowALineOfBox(x1, y2, width, botChars, color1, color1);
}

//等待回车键
void WaitEnter() {
	KeyValueStru key;
	while(1) {
		key = kbhit();
		if(key.VKey == ENTERKEY) {
			break; 
		}
	}
}

signed main() {
	clrscr(); 

	const char * S_S_Box = "谀砍 忱馁";
	const char * T_S_Box = "履鲁 忱馁";
	const char * B_S_Box = "\xC9\xCD\xBB\xBA\x20\xBA\xC8\xCD\xBC";
	
	//第一个框
	ShowBox(0, 0, 13, 10, S_S_Box, 0x20, 0x70);
	WaitEnter();
	
	//第二个框
	ShowBox(16, 0, 39, 10, T_S_Box, 0x14, 0x70);
	WaitEnter();
	
	//第三个框
	ShowBox(42, 0, 75, 10, B_S_Box, 0xF9, 0x0F);
	WaitEnter();
	
	// 恢复并清屏退出
	textattr(0x07); 
	clrscr();
	
	return 0;
}
