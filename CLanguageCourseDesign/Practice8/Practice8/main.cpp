#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "conio.h"

#define ENTERKEY      0x0d
#define UPCURSOR      38
#define LEFTCURSOR    37
#define RIGHTCURSOR   39
#define DOWNCURSOR    40
#define ESCKey        27
#define ALTXKey       18
#define SELECTATTR    0x20       
#define NOSELECTATTR  0x70       
#define MAINMENULINE  1      

typedef signed short int ShortInt;

//菜单项结构体
struct MenuItemStru {
	ShortInt SubMenuItemCount;  //子菜单数量
	ShortInt SubMenuItemWidth;  //子菜单宽度
	MenuItemStru * SubMenuItemAddr; //指向子菜单首地址的指针
	ShortInt MenuItemStrWidth;  //当前菜单文本的长度
	char * MenuItemStrAddr; //当前菜单的文本内容
};

//历史状态栈
struct MenuSelectStru {
	ShortInt MenuIndex, MenuItemTotal; //当前索引和本层的总项数
	MenuItemStru * pMenu;  //指向本层菜单数据的指针      
	PCHAR_INFO pSaveText;  //显存备份区       
	bool  DropDownMenu;                
	ShortInt left, top, right, bottom; //当前菜单在屏幕上的区域坐标
};

CHAR_INFO ThirdSave[2000], SecondSave[2000], FirstSave[2000]; 
MenuSelectStru His[4]; //菜单栈
int Layer = 0; //栈顶指针
bool isRunning = true;
int MainMenuItemCol[50]; //记录主菜单每一项的水平起始坐标
int MainMenuCount = 0;   //主菜单的总个数

#define MAX_LINES 500
struct ParsedLine {
	int level;
	char text[100];
};

ParsedLine lines[MAX_LINES];
int lineCount = 0;

//读取菜单数据并计算层级
void LoadMenuData(const char* filename) {
	FILE* fp = fopen(filename, "r");
	if (!fp) {
		exit(1);
	}
	char buf[200];
	while (fgets(buf, 200, fp)) {
		int len = strlen(buf);
		//清理行尾的换行符
		while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) buf[--len] = '\0';
		if (len == 0) continue; 
		int spaces = 0;
		while (buf[spaces] == ' ') spaces++;
		lines[lineCount].level = spaces / 4; 
		strcpy(lines[lineCount].text, buf + spaces); 
		lineCount++;
	}
	fclose(fp);
}

//建多叉树
MenuItemStru* BuildTree(int currentLevel, int &currentIndex, int &outCount) {
	int count = 0;
	int tempIndex = currentIndex;
	//找出有几个同层级的菜单项，好申请内存
	while (tempIndex < lineCount && lines[tempIndex].level >= currentLevel) {
		if (lines[tempIndex].level == currentLevel) count++;
		tempIndex++;
	}
	outCount = count;
	if (count == 0) return NULL;
	
	MenuItemStru* arr = (MenuItemStru*)malloc(sizeof(MenuItemStru) * count);
	int i = 0;
	//填入数据
	while (currentIndex < lineCount && lines[currentIndex].level >= currentLevel) {
		if (lines[currentIndex].level == currentLevel) {
			int len = strlen(lines[currentIndex].text);
			arr[i].MenuItemStrWidth = len;
			arr[i].MenuItemStrAddr = (char*)malloc(len + 1);
			strcpy(arr[i].MenuItemStrAddr, lines[currentIndex].text);
			currentIndex++;
			
			int childCount = 0;
			MenuItemStru* children = NULL;
			// 如果发现下一行缩进更深，说明是子菜单，递归调用自己
			if (currentIndex < lineCount && lines[currentIndex].level > currentLevel) {
				children = BuildTree(currentLevel + 1, currentIndex, childCount);
			}
			arr[i].SubMenuItemCount = childCount;
			arr[i].SubMenuItemAddr = children;
			arr[i].SubMenuItemWidth = 0; 
			i++;
		} else {
			currentIndex++;
		}
	}
	return arr;
}

//BFS遍历
void PrintNodes(MenuItemStru* root, int rootCount) {
	if (!root || rootCount == 0) return;
	
	//使用数组模拟队列，存储等待打印的节点数组指针及其长度
	MenuItemStru* queue[500];
	int counts[500];
	int head = 0, tail = 0;
	
	//根节点数组入队
	queue[tail] = root;
	counts[tail] = rootCount;
	tail++;
	
	while (head < tail) {
		MenuItemStru* currentArr = queue[head];
		int currentCount = counts[head];
		head++;
		
		//打印当前同级数组中的所有项
		for (int i = 0; i < currentCount; i++) {
			printf("%s\n", currentArr[i].MenuItemStrAddr);
			
			//如果有子菜单，按顺序推入队尾等待打印
			if (currentArr[i].SubMenuItemCount > 0 && currentArr[i].SubMenuItemAddr != NULL) {
				queue[tail] = currentArr[i].SubMenuItemAddr;
				counts[tail] = currentArr[i].SubMenuItemCount;
				tail++;
			}
		}
	}
}

//屏幕底下输出debug层级状态
void UpdateDebugPanel() {
	gotoxy(2, 16); textattr(0x70);
	printf("  Layer: %d                                                                   ", Layer);
	gotoxy(2, 17);
	printf("  Index Total SubMenu             Left Top Right Bottom                     ");
	
	for (int i = 0; i <= Layer && i < 4; i++) {
		gotoxy(2, 18 + i);
		char parentName[20] = "no parent";
		if (i > 0) {
			strcpy(parentName, His[i-1].pMenu[His[i-1].MenuIndex].MenuItemStrAddr);
		}
		printf("  %3d   %3d   %-17s %4d %4d %4d %4d                     ", 
			His[i].MenuIndex, His[i].MenuItemTotal, parentName,
			His[i].left, His[i].top, His[i].right, His[i].bottom);
	}
	// 清理残留层级数据
	for (int i = Layer + 1; i < 4; i++) {
		gotoxy(2, 18 + i);
		printf("                                                                            ");
	}
}

//绘制边框的单行
void ShowALineOfBox(int x, int y, int width, const char* boxChars, int color1, int color2) {
	gotoxy(x, y);
	textattr(color1); printf("%c", boxChars[0]);
	textattr(color2); for (int i = 0; i < width - 2; i++) printf("%c", boxChars[1]);
	textattr(color1); printf("%c", boxChars[2]);
}

//绘制完整的方框背景
void ShowBox(int x1, int y1, int x2, int y2, const char* boxStr, int color1, int color2) {
	int width = x2 - x1 + 1;
	int height = y2 - y1 + 1;
	char topChars[4] = {boxStr[0], boxStr[1], boxStr[2], '\0'};
	char midChars[4] = {boxStr[3], boxStr[4], boxStr[5], '\0'};
	char botChars[4] = {boxStr[6], boxStr[7], boxStr[8], '\0'};
	
	ShowALineOfBox(x1, y1, width, topChars, color1, color1);
	for (int i = 1; i < height - 1; i++) ShowALineOfBox(x1, y1 + i, width, midChars, color1, color2);
	ShowALineOfBox(x1, y2, width, botChars, color1, color1);
}

//局部刷新单个菜单项的颜色
void ShowMenuItem(int currentLayer, int index, int attr) {
	int x, y;
	MenuItemStru *pMenu = His[currentLayer].pMenu;
	if (currentLayer == 0) {
		x = MainMenuItemCol[index];
		y = MAINMENULINE;
	} else {
		x = His[currentLayer].left + 1;       
		y = His[currentLayer].top + 1 + index;    
	}
	gotoxy(x, y);
	textattr(attr);
	printf("%s", pMenu[index].MenuItemStrAddr);
}

//渲染当前整层的菜单内容
void ShowMenu(int currentLayer, MenuSelectStru His[]) {
	int total = His[currentLayer].MenuItemTotal;
	if (currentLayer > 0) {
		const char * S_S_Box = "谀砍 忱馁";
		ShowBox(His[currentLayer].left, His[currentLayer].top, 
			His[currentLayer].right, His[currentLayer].bottom, 
			S_S_Box, NOSELECTATTR, NOSELECTATTR);
	}
	for (int i = 0; i < total; i++) {
		if (i == His[currentLayer].MenuIndex) {
			//如果是当前选中的菜单项，用绿色高亮
			ShowMenuItem(currentLayer, i, SELECTATTR);
		} else {
			//否则用默认灰色
			ShowMenuItem(currentLayer, i, NOSELECTATTR);
		}
	}
}

void EnterAction(); 


void LeftAction() {
	if (Layer == 0) { // 主菜单的左右移动
		ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR); 
		His[Layer].MenuIndex = (His[Layer].MenuIndex - 1 + His[Layer].MenuItemTotal) % His[Layer].MenuItemTotal;
		ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR);
		UpdateDebugPanel();
	} 
	//切换上一个主菜单
	else if (Layer == 1) {
		puttext(His[Layer].left, His[Layer].top, His[Layer].right, His[Layer].bottom, His[Layer].pSaveText);
		Layer--;
		
		ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR); 
		His[Layer].MenuIndex = (His[Layer].MenuIndex - 1 + His[Layer].MenuItemTotal) % His[Layer].MenuItemTotal;
		ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR);
		
		EnterAction(); //触发打开新菜单
	}
}

void RightAction() {
	if (Layer == 0) {
		ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR);
		His[Layer].MenuIndex = (His[Layer].MenuIndex + 1) % His[Layer].MenuItemTotal;
		ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR);
		UpdateDebugPanel();
	} 
	//切换下一个主菜单
	else if (Layer == 1) {
		puttext(His[Layer].left, His[Layer].top, His[Layer].right, His[Layer].bottom, His[Layer].pSaveText);
		Layer--;
		
		ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR);
		His[Layer].MenuIndex = (His[Layer].MenuIndex + 1) % His[Layer].MenuItemTotal;
		ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR);
		
		EnterAction(); //触发打开新菜单
	}
}

void UpAction() {
	if (Layer > 0) { //只允许在子菜单中上下移动
		ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR);
		His[Layer].MenuIndex = (His[Layer].MenuIndex - 1 + His[Layer].MenuItemTotal) % His[Layer].MenuItemTotal;
		ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR);
		UpdateDebugPanel();
	}
}

void DownAction() {
	if (Layer > 0) {
		ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR);
		His[Layer].MenuIndex = (His[Layer].MenuIndex + 1) % His[Layer].MenuItemTotal;
		ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR);
		UpdateDebugPanel();
	}
}

//打开子菜单
void EnterAction() {
	MenuItemStru *pMenu = His[Layer].pMenu;
	int idx = His[Layer].MenuIndex;
	
	//左下方Enter提示
	gotoxy(0, 24); 
	textattr(SELECTATTR); 
	printf("You press enter key!");
	
	if (pMenu[idx].SubMenuItemCount > 0) {
		int nextLayer = Layer + 1;
		if(nextLayer > 3) return; //防止栈溢出
		
		His[nextLayer].pMenu = pMenu[idx].SubMenuItemAddr;
		His[nextLayer].MenuItemTotal = pMenu[idx].SubMenuItemCount;
		His[nextLayer].MenuIndex = 0; 
		
		//动态计算子菜单应该有多宽
		int max_len = 0;
		for(int c = 0; c < His[nextLayer].MenuItemTotal; c++) {
			int len = strlen(His[nextLayer].pMenu[c].MenuItemStrAddr);
			if(len > max_len) max_len = len;
		}
		
		if(Layer == 0) His[nextLayer].left = MainMenuItemCol[idx] - 1; 
		else His[nextLayer].left = His[Layer].right; 
		
		His[nextLayer].top = (Layer == 0) ? (MAINMENULINE + 1) : (His[Layer].top + 1 + idx);
		His[nextLayer].right = His[nextLayer].left + max_len + 3; 
		His[nextLayer].bottom = His[nextLayer].top + His[nextLayer].MenuItemTotal + 1;
		
		//备份底部的屏幕像素
		gettext(His[nextLayer].left, His[nextLayer].top, His[nextLayer].right, His[nextLayer].bottom, His[nextLayer].pSaveText);
		
		Layer++;
		ShowMenu(Layer, His);
		UpdateDebugPanel();
	} else {
		//叶子节点
		gotoxy(2, 23); textattr(0x70);
	}
}

//收起子菜单
void EscAction() {
	if (Layer > 0) {
		//将备份的像素覆盖回去，达到消除菜单的效果
		puttext(His[Layer].left, His[Layer].top, His[Layer].right, His[Layer].bottom, His[Layer].pSaveText);
		Layer--;
		UpdateDebugPanel();
	} else {
		//最顶层按ESC，退出程序
		isRunning = false;
	}
}

void AltXAction() {
	isRunning = false; //退出主循环
}

//定义表驱动的数据结构
typedef struct {
	int keyvalue;
	void (*fun)(); 
} JumpTable;

//绑定按键和对应的执行函数
JumpTable actionTable[] = {
	{LEFTCURSOR,  LeftAction},
	{RIGHTCURSOR, RightAction},
	{UPCURSOR,    UpAction},
	{DOWNCURSOR,  DownAction},
	{ENTERKEY,    EnterAction},   
	{ESCKey,      EscAction},
	{ALTXKey,     AltXAction}
};
int tableSize = sizeof(actionTable) / sizeof(actionTable[0]);

//表驱动引擎
void MenuControl() {
	KeyValueStru key;
	while(isRunning) {
		key = kbhit(); 
		//查表执行
		for (int i = 0; i < tableSize; i++) {
			if (key.VKey == actionTable[i].keyvalue || 
				(key.AscChar != 0 && key.AscChar == actionTable[i].keyvalue)) {
				actionTable[i].fun(); 
				break;
			}
		}
	}
}

signed main() {
	// 隐藏光标
	_setcursortype(_NOCURSOR);
	clrscr(); 
	
	LoadMenuData("TurboC.txt"); 
	int rootIndex = 0;
	MenuItemStru* rootMenu = BuildTree(0, rootIndex, MainMenuCount);
	
	//BFS遍历检查多叉树
	PrintNodes(rootMenu, MainMenuCount);
	
	//按回车键进入图形界面
	while(1) {
		KeyValueStru key = kbhit();
		if (key.VKey == ENTERKEY || key.AscChar == ENTERKEY) break;
	}
	
	//计算主菜单坐标
	int currentX = 2; 
	for(int i = 0; i < MainMenuCount; i++) {
		MainMenuItemCol[i] = currentX;
		currentX += strlen(rootMenu[i].MenuItemStrAddr) + 4; 
	}
	
	//将第一层放入历史栈底部
	His[0].MenuIndex = 0;
	His[0].MenuItemTotal = MainMenuCount;
	His[0].pMenu = rootMenu;
	His[1].pSaveText = FirstSave;
	His[2].pSaveText = SecondSave;
	His[3].pSaveText = ThirdSave;
	
	//清屏，绘制图形界面
	clrscr(); 
	const char * S_S_Box = "谀砍 忱馁";
	ShowBox(0, 2, 79, 24, S_S_Box, 0x1F, 0x70); 
	
	textattr(NOSELECTATTR);
	gotoxy(0, MAINMENULINE);
	for(int i = 0; i < 80; i++) printf(" "); 
	
	Layer = 0;
	ShowMenu(Layer, His);
	UpdateDebugPanel(); 
	
	//交给表驱动引擎接管按键
	MenuControl(); 
	
	//恢复设置
	textattr(0x07); 
	clrscr();
	_setcursortype(_NORMALCURSOR); 
	return 0;
}
