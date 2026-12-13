#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>
#include <time.h>

/* 길이 설정
WIDTH : 박스 가로 길이
HEIGHT : 박스 세로 길이
BG_WIDTH : 배경 가로 길이
BG_HEIGHT : 배경 세로 길이 */
#define WIDTH 5
#define HEIGHT 5
#define BG_WIDTH 30
#define BG_HEIGHT 20

// 프레임 속도 설정
#define TIME_STEP 100

/* 표현 문자 설정
BOX_PAT : 박스 표현 문자
BG_PAT : 배경(벽) 표현 문자 */
#define BOX_PAT "# "
#define BG_PAT "@ "

// 좌표 구조체
typedef struct{
    int x;
    int y;
} Cordinate;

Cordinate origin;
Cordinate diff;

// 초기화 함수
void init(){
    // 커서 안보이게 설정하기 using windows API
    CONSOLE_CURSOR_INFO cursorInfo; // 커서 정보 구조체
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

// 배경(벽) 그리는 함수
void drawBG(){
    for(int i = 0; i < BG_WIDTH; i++) printf(BG_PAT);
    printf("\n");
    for(int i = 1; i < BG_HEIGHT-1; i++){
        printf(BG_PAT);
        for(int j = 1; j < BG_WIDTH-1; j++) printf("  ");
        printf(BG_PAT);
        printf("\n");
    }
    for(int i = 0; i < BG_WIDTH; i++) printf(BG_PAT);
}

// 박스 그리는 함수
void drawBox(){
    for(int i = 0; i < origin.y; i++) printf("\n");
    for(int i = 0; i < HEIGHT; i++){
        printf(BG_PAT);
        for(int k = 1; k < origin.x; k++) printf("  ");
        for(int j = 0; j < WIDTH; j++)
            printf(BOX_PAT);
        printf("\n");
    }
}

// 커서 위치 이동 함수 using windows API
void moveCursor(int x, int y){
    COORD pos = { (SHORT)x, (SHORT)y }; // 좌표 구조체 in windows API
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 그리기 함수
void draw(){
    system("cls");
    drawBG();
    moveCursor(0, 0);
    drawBox();
    Sleep(TIME_STEP);
}

bool isCollisionX(){
    return !(1 < origin.x && (origin.x + WIDTH) < BG_WIDTH -1);
}

bool isCollisionY(){
    return !(1 < origin.y && (origin.y + HEIGHT) < BG_HEIGHT -1);
}

// 박스 위치 이동 함수
void moveBox(){
    if(isCollisionX()) diff.x *= -1;
    if(isCollisionY()) diff.y *= -1;
    origin.x += diff.x;
    origin.y += diff.y;
}

void main(){
    init();
    while(true){
        draw();
        moveBox();
    }
}