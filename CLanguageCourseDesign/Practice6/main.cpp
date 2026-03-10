#include <stdio.h>
#include <windows.h>
#include "conio.h"

#define UPCURSOR      38
#define LEFTCURSOR    37
#define RIGHTCURSOR   39
#define DOWNCURSOR    40
#define ESCKey        27
#define SELECTATTR    0x20       
#define NOSELECTATTR  0x70       
#define MAINMENULINE  1          
#define MAINMENUCOUNT 8          

typedef signed short int ShortInt;

struct MenuItemStru {
	ShortInt SubMenuItemCount;      
	ShortInt SubMenuItemWidth;      
	MenuItemStru * SubMenuItemAddr; 
	ShortInt MenuItemStrWidth;      
	char * MenuItemStrAddr;       
};

struct MenuSelectStru {
	ShortInt MenuIndex, MenuItemTotal; 
	MenuItemStru * pMenu;              
	PCHAR_INFO pSaveText;              
	bool  DropDownMenu;                
	ShortInt left, top, right, bottom; 
};


MenuItemStru FileSubM[9] ={
	{0,0,0,11,(char*)"Load     F3"}, {0,0,0,11,(char*)"Pick Alt-F3"},
	{0,0,0,3 ,(char*)"New"},         {0,0,0,0 ,(char*)"Save     F2"},
	{0,0,0,0 ,(char*)"Write to"},    {0,0,0,0 ,(char*)"Diretory"},
	{0,0,0,0 ,(char*)"Change Dir"},  {0,0,0,0 ,(char*)"Os Shell"},
	{0,0,0,11,(char*)"Quit  Alx-X"}
};

MenuItemStru MainMenu[MAINMENUCOUNT]={
	{0x09, 0, FileSubM, 4, (char*)"File"}, {0, 0, 0, 4, (char*)"Edit"},
	{0, 0, 0, 3, (char*)"Run"},            {0, 0, 0, 7, (char*)"Compile"},
	{0, 0, 0, 7, (char*)"Project"},        {0, 0, 0, 7, (char*)"Options"},
	{0, 0, 0, 5, (char*)"Debug"},          {0, 0, 0, 11, (char*)"Break/Watch"}
};

int MainMenuItemCol[MAINMENUCOUNT]={3,11,19,25,35,46,57,71};  

CHAR_INFO ThirdSave[1000], SecondSave[1000], FirstSave[1000];
MenuSelectStru His[4]={
	{0, MAINMENUCOUNT, MainMenu, 0, false, 0, 0, 0, 0}, 
	{0, 0, 0, FirstSave,  false, 0, 0, 0, 0},             
	{0, 0, 0, SecondSave, false, 0, 0, 0, 0},             
	{0, 0, 0, ThirdSave,  false, 0, 0, 0, 0}              
};

int Layer = 0; 
bool isRunning = true; 

void ShowALineOfBox(int x, int y, int width, const char* boxChars, int color1, int color2) {
	gotoxy(x, y); textattr(color1); printf("%c", boxChars[0]);
	textattr(color2); for (int i = 0; i < width - 2; i++) printf("%c", boxChars[1]);
	textattr(color1); printf("%c", boxChars[2]);
}

void ShowBox(int x1, int y1, int x2, int y2, const char* boxStr, int color1, int color2) {
	char topChars[4] = {boxStr[0], boxStr[1], boxStr[2], '\0'};
	char midChars[4] = {boxStr[3], boxStr[4], boxStr[5], '\0'};
	char botChars[4] = {boxStr[6], boxStr[7], boxStr[8], '\0'};
	ShowALineOfBox(x1, y1, x2-x1+1, topChars, color1, color1);
	for (int i = 1; i < y2-y1; i++) ShowALineOfBox(x1, y1 + i, x2-x1+1, midChars, color1, color2);
	ShowALineOfBox(x1, y2, x2-x1+1, botChars, color1, color1);
}

void ShowMenuItem(int currentLayer, int index, int attr) {
	int x, y;
	if (currentLayer == 0) { x = MainMenuItemCol[index]; y = MAINMENULINE; } 
	else { x = His[currentLayer].left + 1; y = His[currentLayer].top + 1 + index; }
	gotoxy(x, y); textattr(attr); printf("%s", His[currentLayer].pMenu[index].MenuItemStrAddr);
}

void ShowMenu(int currentLayer, MenuSelectStru His[]) {
	if (currentLayer > 0) ShowBox(His[currentLayer].left, His[currentLayer].top, His[currentLayer].right, His[currentLayer].bottom, "谀砍 忱馁", NOSELECTATTR, NOSELECTATTR);
	for (int i = 0; i < His[currentLayer].MenuItemTotal; i++) ShowMenuItem(currentLayer, i, (i == His[currentLayer].MenuIndex) ? SELECTATTR : NOSELECTATTR);
}

void LeftAction() {
	if (Layer == 0) { ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR); His[Layer].MenuIndex = (His[Layer].MenuIndex - 1 + His[Layer].MenuItemTotal) % His[Layer].MenuItemTotal; ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR); }
}
void RightAction() {
	if (Layer == 0) { ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR); His[Layer].MenuIndex = (His[Layer].MenuIndex + 1) % His[Layer].MenuItemTotal; ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR); }
}
void UpAction() {
	if (Layer > 0) { ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR); His[Layer].MenuIndex = (His[Layer].MenuIndex - 1 + His[Layer].MenuItemTotal) % His[Layer].MenuItemTotal; ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR); }
}
void DownAction() {
	if (Layer > 0) { ShowMenuItem(Layer, His[Layer].MenuIndex, NOSELECTATTR); His[Layer].MenuIndex = (His[Layer].MenuIndex + 1) % His[Layer].MenuItemTotal; ShowMenuItem(Layer, His[Layer].MenuIndex, SELECTATTR); }
}
void EscAction() { isRunning = false; }

typedef struct { int keyvalue; void (*fun)(); } JumpTable;
JumpTable actionTable[] = { {LEFTCURSOR, LeftAction}, {RIGHTCURSOR, RightAction}, {UPCURSOR, UpAction}, {DOWNCURSOR, DownAction}, {ESCKey, EscAction} };

void MenuControl() {
	KeyValueStru key;
	while(isRunning) {
		key = kbhit(); 
		for (int i = 0; i < 5; i++) {
			if (key.VKey == actionTable[i].keyvalue) { actionTable[i].fun(); break; }
		}
	}
}

signed main() {
	_setcursortype(_NOCURSOR); clrscr(); 
	ShowBox(0, 2, 79, 24, "谀砍 忱馁", 0x1F, 0x70); 
	textattr(NOSELECTATTR); gotoxy(0, MAINMENULINE); for(int i = 0; i < 80; i++) printf(" "); 
	
	Layer = 1; His[1].MenuIndex = 0; His[1].MenuItemTotal = 9; His[1].pMenu = FileSubM;
	His[1].left = 2; His[1].top = 2; His[1].right = 16; His[1].bottom = 12;
	
	ShowMenu(0, His); ShowMenu(1, His);
	MenuControl(); 
	
	textattr(0x07); clrscr(); _setcursortype(_NORMALCURSOR); 
	return 0;
}
