#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>
#include <time.h>

/* 길이 설정
WIDTH : 박스 가로 길이
HEIGHT : 박스 세로 길이
BG_WIDTH : 배경 가로 길이
BG_HEIGHT : 배경 세로 길이
*/
#define WIDTH 5
#define HEIGHT 5
#define BG_WIDTH 30
#define BG_HEIGHT 20

typedef struct{
    int x;
    int y;
} Cordinate;

Cordinate origin;
Cordinate diff;

void init(){
    // 커서 안보이게 설정하기
    CONSOLE_CURSOR_INFO cursorInfo; // 커서 구조체
    cursorInfo.bVisible = false; // 커서 시각화 여부
    cursorInfo.dwSize = 1; // 커서 사이즈 1~100
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo); // 커서 설정 적용

    // 박스 시작 좌표 설정 (랜덤)
    srand((unsigned int)time(NULL));
    origin.x = rand() % (BG_WIDTH - WIDTH - 1) + 1;
    origin.y = rand() % (BG_HEIGHT - HEIGHT - 1) + 1;
    diff.x = diff.y = rand() % 3 - 1;
    if(diff.x == 0 && diff.y == 0) diff.x = diff.y = 1;
}

void drawBox(){
    system("cls");
    for(int i = 0; i < origin.y; i++) printf("\n");
    for(int i = 0; i < HEIGHT; i++){
        for(int k = 0; k < origin.x; k++) printf("  ");
        for(int j = 0; j < WIDTH; j++)
            printf("# ");
        printf("\n");
    }
    Sleep(100);
}

bool isCollisionX(){
    return !(0 < origin.x && (origin.x + WIDTH) < BG_WIDTH);
}

bool isCollisionY(){
    return !(0 < origin.y && (origin.y + HEIGHT) < BG_HEIGHT);
}

void moveBox(){
    if(isCollisionX()) diff.x *= -1;
    if(isCollisionY()) diff.y *= -1;
    origin.x += diff.x;
    origin.y += diff.y;
}

int main(){
    init();
    while(true){
        drawBox();
        moveBox();
    }
    return 0;
}
