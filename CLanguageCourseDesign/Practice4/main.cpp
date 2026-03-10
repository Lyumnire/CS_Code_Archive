#include <stdio.h>
#include <windows.h>
#include "conio.h"

#define ENTERKEY      0x0d
#define UPCURSOR      38
#define LEFTCURSOR    37
#define RIGHTCURSOR   39
#define DOWNCURSOR    40
#define ESCKey        27
#define SELECTATTR    0x20       // 选中时的颜色
#define NOSELECTATTR  0x70       // 未选中颜色
#define MAINMENULINE  1          // 主菜单显示行
#define MAINMENUCOUNT 8          // 主菜单项数目

typedef signed short int ShortInt;

struct MenuItemStru {
	ShortInt SubMenuItemCount;      // 子菜单的数目
	ShortInt SubMenuItemWidth;      // 子菜单的宽度
	MenuItemStru * SubMenuItemAddr; // 子菜单数据结构地址
	ShortInt MenuItemStrWidth;      // 菜单项字符串长度
	char * MenuItemStrAddr;       // 菜单项的字符串地址
};

struct MenuSelectStru {
	ShortInt MenuIndex, MenuItemTotal; // 当前选中的索引，总项数
	MenuItemStru * pMenu;              // 指向当前菜单层的结构体数组
	PCHAR_INFO pSaveText;              // 屏幕备份区指针
	bool  DropDownMenu;                // 是否已下拉
	ShortInt left, top, right, bottom; // 菜单占用的屏幕区域
};

//菜单数据实例
// File 子菜单的字符串
char * LoadStr = (char*)"Load     F3";
char * PickStr = (char*)"Pick Alt-F3";
char * NewStr  = (char*)"New";
char * QuitStr = (char*)"Quit  Alx-X";

//File子菜单结构体数组
MenuItemStru FileSubM[9] ={
	{0,0,0,11,LoadStr},
	{0,0,0,11,PickStr},
	{0,0,0,3 ,NewStr},
	{0,0,0,0 ,(char*)"Save     F2"},
	{0,0,0,0 ,(char*)"Write to"},
	{0,0,0,0 ,(char*)"Diretory"},
	{0,0,0,0 ,(char*)"Change Dir"},
	{0,0,0,0 ,(char*)"Os Shell"},
	{0,0,0,11,QuitStr}
};

// 主菜单字符串与结构体数组
char * FileStr=(char*)"File";
char * EditStr=(char*)"Edit";
char * RunStr =(char*)"Run";
char * CompStr=(char*)"Compile";
char * ProjStr=(char*)"Project";
char * OptStr =(char*)"Options";
char * DebStr =(char*)"Debug";
char * WatStr =(char*)"Break/Watch";

MenuItemStru MainMenu[MAINMENUCOUNT]={
	{0x09, 0, FileSubM, 4, FileStr},
	{0, 0, 0, 4, EditStr},
	{0, 0, 0, 3, RunStr},
	{0, 0, 0, 7, CompStr},
	{0, 0, 0, 7, ProjStr},
	{0, 0, 0, 7, OptStr},
	{0, 0, 0, 5, DebStr},
	{0, 0, 0, 11, WatStr}
};

int MainMenuItemCol[MAINMENUCOUNT]={3,11,19,25,35,46,57,71};  // 主菜单对应的屏幕列坐标

//历史栈管理数组His
CHAR_INFO ThirdSave[1000], SecondSave[1000], FirstSave[1000];
MenuSelectStru His[4]={
	{0, MAINMENUCOUNT, MainMenu, 0, false, 0, 0, 0, 0}, // Layer 0: 主菜单
	{0, 0, 0, FirstSave,  false, 0, 0, 0, 0},             // Layer 1
	{0, 0, 0, SecondSave, false, 0, 0, 0, 0},             // Layer 2
	{0, 0, 0, ThirdSave,  false, 0, 0, 0, 0}              // Layer 3
};

int Layer = 0; //当前层级管理器

//渲染模块
void ShowALineOfBox(int x, int y, int width, const char* boxChars, int color1, int color2) {
	gotoxy(x, y);
	textattr(color1);
	printf("%c", boxChars[0]);
	textattr(color2);
	for (int i = 0; i < width - 2; i++) printf("%c", boxChars[1]);
	textattr(color1);
	printf("%c", boxChars[2]);
}

void ShowBox(int x1, int y1, int x2, int y2, const char* boxStr, int color1, int color2) {
	int width = x2 - x1 + 1;
	int height = y2 - y1 + 1;
	char topChars[4] = {boxStr[0], boxStr[1], boxStr[2], '\0'};
	char midChars[4] = {boxStr[3], boxStr[4], boxStr[5], '\0'};
	char botChars[4] = {boxStr[6], boxStr[7], boxStr[8], '\0'};
	
	ShowALineOfBox(x1, y1, width, topChars, color1, color1);
	for (int i = 1; i < height - 1; i++) {
		ShowALineOfBox(x1, y1 + i, width, midChars, color1, color2);
	}
	ShowALineOfBox(x1, y2, width, botChars, color1, color1);
}

//统一处理主/子菜单的显示
void ShowMenu(int currentLayer, MenuSelectStru His[]) {
	int i, x, y;
	MenuItemStru *pMenu = His[currentLayer].pMenu;
	int total = His[currentLayer].MenuItemTotal;
	
	//若显示子菜单，先垫一个方框底盘
	if (currentLayer > 0) {
		const char * S_S_Box = "谀砍 忱馁";
		ShowBox(His[currentLayer].left, His[currentLayer].top, 
			His[currentLayer].right, His[currentLayer].bottom, 
			S_S_Box, NOSELECTATTR, NOSELECTATTR);
	}
	
	//循环遍历当前层级的所有菜单项
	for (i = 0; i < total; i++) {
		if (currentLayer == 0) {
			//主菜单：根据固定列坐标横向排布
			x = MainMenuItemCol[i];
			y = MAINMENULINE;
		} else {
			//子菜单：纵向排布
			x = His[currentLayer].left + 1;       
			y = His[currentLayer].top + 1 + i;    
		}
		
		gotoxy(x, y);
		
		// 高亮
		if (i == His[currentLayer].MenuIndex) {
			textattr(SELECTATTR);
		} else {
			textattr(NOSELECTATTR);
		}
		
		printf("%s", pMenu[i].MenuItemStrAddr);
	}
}


int main() {
	clrscr(); 
	
	const char * S_S_Box = "谀砍 忱馁";
	ShowBox(0, 2, 79, 24, S_S_Box, 0x1F, 0x70);
	
	//初始化顶部的主菜单灰色背景条
	textattr(NOSELECTATTR);
	gotoxy(0, MAINMENULINE);
	for(int i = 0; i < 80; i++) printf(" ");
	
	Layer = 0;
	His[0].MenuIndex = 0; 
	ShowMenu(Layer, His);
	
	//拦截等待
	gotoxy(2, 24);
	textattr(0x70); //使用底色相同的颜色输出提示文字，以免破坏画面
	getch();
	
	Layer = 1;
	His[Layer].MenuIndex = 0;           
	His[Layer].MenuItemTotal = 9;       
	His[Layer].pMenu = FileSubM;        
	
	//配置下拉框坐标
	His[Layer].left = 2;   
	His[Layer].top = MAINMENULINE + 1; 
	His[Layer].right = 16; 
	His[Layer].bottom = His[Layer].top + His[Layer].MenuItemTotal + 1; 
	
	//覆盖在桌面背景上画出子菜单
	ShowMenu(Layer, His);
	
	gotoxy(2, 24);
	textattr(0x70);

	getch();
	
	//还原退出
	textattr(0x07); 
	clrscr();
	return 0;
}
