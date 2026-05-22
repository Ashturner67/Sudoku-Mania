#include "iGraphics.h"
#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>
#pragma comment(lib, "Winmm.lib")
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800

int MenuState = 0;		// indicates which menu the player is in, 0 is homepage
int PlayState = 0;		// indicates if someone's playing
int GameType = 0;		// 6*6 is mode 1 and 9*9 mode 2
int GameDifficulty = 0; // shows which difficulty is chosen
bool music = true;		// music on naki off
char MenuPic[4][50] = {"asset\\new.bmp", "asset\\new_game.bmp", "asset\\HIGH_SCORE_null.bmp", "asset\\how_to_play.bmp"};
char tickPic[1][20] = {"asset\\tick.bmp"};
char PlayPic[3][50] = {"asset\\playstate1.bmp", "asset\\playstate2.bmp", "asset\\playstate3.bmp"};
char DifficultyName[3][10] = {"Easy", "Medium", "Hard"};
char PuzzleTemplates[7][30] = {"puzzles\\6_easy_1.txt","puzzles\\6_easy_2.txt","puzzles\\6_medium.txt","puzzles\\6_hard.txt","puzzles\\9_easy.txt","puzzles\\9_medium.txt","puzzles\\9_hard.txt"};
char PuzzleSolves[7][30] = {"puzzles\\6_easy_1_solve.txt","puzzles\\6_easy_2_solve.txt","puzzles\\6_medium_solve.txt","puzzles\\6_hard_solve.txt","puzzles\\9_easy_solve.txt","puzzles\\9_medium_solve.txt","puzzles\\9_hard_solve.txt"};
int puzzle_9[9][9];
int puzzle_6[6][6];
int solve_9[9][9];
int solve_6[6][6];
int puzzleLoaded = 0;
int selectedRow = 0;
int selectedCol = 0;
int selectedSubGrid = 0; // each number represents a particular rectangular subgrid
int col_x = 0;
int row_y = 0;
int subgrid_x = 0;
int subgrid_y = 0;
int time_s = 0;
int mistakes = 0;
int FinishCounter = 0;
int minutes;
int seconds;
char timeCounter[15];
char mistakeCount[10];

typedef struct
{
	double x;
	double y;
	int num;
	int initprint;
}CoOrds;

CoOrds data6[6][6];
CoOrds data9[9][9];

void musicplay(bool music)
{
	if (music)
	{
		PlaySoundA("music\\bg.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
	}
	else
		PlaySoundA(0, 0, 0);
}
void PlayStateText(void)
{
	// 105,640
	iSetColor(0, 0, 0);
	iText(105, 640, DifficultyName[GameDifficulty - 1], GLUT_BITMAP_HELVETICA_18);
	iText(625,640,timeCounter,GLUT_BITMAP_HELVETICA_18);
	sprintf(mistakeCount,"%d",mistakes);
	iText(305,640,mistakeCount,GLUT_BITMAP_HELVETICA_18);
	iText(478,640,"N/A",GLUT_BITMAP_HELVETICA_18);
}
void HomePage(void)
{
	if (MenuState == 0)
		iShowBMP(0, 0, MenuPic[0]);
	if (MenuState == 1)
	{
		iShowBMP(0, 0, MenuPic[1]);
	}
	if (MenuState == 2)
	{
		iShowBMP(0, 0, MenuPic[2]);
	}
	if (MenuState == 3)
	{
		iShowBMP(0, 0, MenuPic[3]);
	}
}
void Tickmark(void)
{
	if (MenuState == 1 && PlayState == 0)
	{
		if (GameType != 0)
			iShowBMP2(60 + (GameType - 1) * 337, 435, tickPic[0], 0);
		if (GameDifficulty != 0)
			iShowBMP2(25 + (GameDifficulty - 1) * 258, 230, tickPic[0], 0);
	}
}
void MenuButtons(int mx, int my)
{
	if (MenuState == 0)
	{
		if (mx >= 257 && mx <= 528 && my >= 382 && my <= 498)
			MenuState = 1;
		if (mx >= 232 && mx <= 552 && my >= 275 && my <= 361)
			MenuState = 2;
		if ((mx >= 240 && mx <= 560 && my >= 164 && my <= 242) || (mx >= 240 && mx <= 262 && my >= 145 && my <= 164))
			MenuState = 3;
		if (mx >= 343 && mx <= 474 && my >= 39 && my <= 96)
			exit(0);
	}
}
void BackButton(int mx, int my)
{
	if (mx >= 40 && mx <= 160 && my >= 704 && my <= 780 && MenuState != 0 && PlayState == 0)
	{
		MenuState = 0;
		PlayState = 0;
	}
}
void MusicLogo(void)
{
	if (music == true)
	{
		iShowBMP2(24, 16, "asset\\soundon.bmp", 255);
	}
	else if (music == false)
	{
		iShowBMP2(16, 16, "asset\\soundoff.bmp", 255);
	}
}
void NewGameButtons(int mx, int my)
{
	if (MenuState == 1 && PlayState == 0)
	{
		if (my >= 433 && my <= 501)
		{
			if (mx >= 122 && mx <= 328)
				GameType = 1;
			if (mx >= 459 && mx <= 665)
				GameType = 2;
		}
		if (my >= 180 && my <= 307)
		{
			if (mx >= 80 && mx <= 204)
				GameDifficulty = 1;
			if (mx >= 338 && mx <= 462)
				GameDifficulty = 2;
			if (mx >= 596 && mx <= 720)
				GameDifficulty = 3;
		}
		if (mx >= 334 && mx <= 465 && my >= 42 && my <= 117 && GameDifficulty != 0 && GameType != 0)
			PlayState = 1;
	}
}
void PauseMenuButtons(int mx, int my)
{
	// Home Button
	if ((mx >= 30 && mx <= 124 && my >= 690 && my <= 784 && PlayState==2) || (mx >= 620 && mx <= 714 && my >= 690 && my <= 784 && PlayState==3))
	{
		MenuState = 0;
		PlayState = 0;
		GameType = 0;
		GameDifficulty = 0;
		FinishCounter = 0;
	}
	if (mx >= 270 && mx <= 530 && my >= 270 && my <= 530 && PlayState==2)
		PlayState = 1; // Pause Button

}
void MusicButton(int mx, int my)
{
	if (mx >= 19 && mx <= 121 && my >= 34 && my <= 118)
	{
		music = !music;
		musicplay(music);
	}
}
void SubGridSelection(int mx, int my)
{
	if (PlayState == 0)
	{
		subgrid_x = 0;
		subgrid_y = 0;
		selectedSubGrid = 0;
	}
	// For 6*6 sudoku
	if ((GameType == 1 && PlayState == 1) && (mx >= 199 && mx <= 611 && my >= 115 && my <= 607))
	{
		if (my >= 444 && my <= 607)
		{
			subgrid_y = 444;
			if (mx >= 197 && mx <= 405)
			{
				selectedSubGrid = 1;
				subgrid_x = 200;
			}
			if (mx >= 406 && mx <= 611)
			{
				selectedSubGrid = 2;
				subgrid_x = 406;
			}
		}
		if (my >= 276 && my <= 443)
		{
			subgrid_y = 276;
			if (mx >= 197 && mx <= 405)
			{
				selectedSubGrid = 3;
				subgrid_x = 200;
			}
			if (mx >= 406 && mx <= 611)
			{
				selectedSubGrid = 4;
				subgrid_x = 406;
			}
		}
		if (my >= 115 && my <= 275)
		{
			subgrid_y = 115;
			if (mx >= 197 && mx <= 405)
			{
				selectedSubGrid = 5;
				subgrid_x = 200;
			}
			if (mx >= 406 && mx <= 611)
			{
				selectedSubGrid = 6;
				subgrid_x = 406;
			}
		}
	}
	// For 9*9 sudoku
	if ((GameType == 2 && PlayState == 1) && (mx >= 155 && mx <= 650 && my >= 116 && my <= 609))
	{
		if (my >= 445 && my <= 609)
		{
			subgrid_y = 445;
			if (mx >= 155 && mx <= 320)
			{
				selectedSubGrid = 1;
				subgrid_x = 155;
			}
			if (mx >= 321 && mx <= 486)
			{
				selectedSubGrid = 2;
				subgrid_x = 321;
			}
			if (mx >= 487 && mx <= 650)
			{
				selectedSubGrid = 3;
				subgrid_x = 487;
			}
		}
		if (my >= 280 && my <= 444)
		{
			subgrid_y = 280;
			if (mx >= 155 && mx <= 320)
			{
				selectedSubGrid = 4;
				subgrid_x = 155;
			}
			if (mx >= 321 && mx <= 486)
			{
				selectedSubGrid = 5;
				subgrid_x = 321;
			}
			if (mx >= 487 && mx <= 650)
			{
				selectedSubGrid = 6;
				subgrid_x = 487;
			}
		}
		if (my >= 116 && my <= 279)
		{
			subgrid_y = 114;
			if (mx >= 155 && mx <= 320)
			{
				selectedSubGrid = 7;
				subgrid_x = 155;
			}
			if (mx >= 321 && mx <= 486)
			{
				selectedSubGrid = 8;
				subgrid_x = 321;
			}
			if (mx >= 487 && mx <= 650)
			{
				selectedSubGrid = 9;
				subgrid_x = 487;
			}
		}
	}
}
void CellLocation(void){
	//For 6*6 Sudoku
	if (GameType == 1 && PlayState == 1){
		//For Column X Co-ordinates 
		if(selectedCol==1) col_x = 199;
		if(selectedCol==2) col_x = 268;
		if(selectedCol==3) col_x = 336;
		if(selectedCol==4) col_x = 405;
		if(selectedCol==5) col_x = 476;
		if(selectedCol==6) col_x = 544;
		//For Row Y Co-ordinates
		if(selectedRow==1) row_y = 524;
		if(selectedRow==2) row_y = 445;
		if(selectedRow==3) row_y = 361;
		if(selectedRow==4) row_y = 278;
		if(selectedRow==5) row_y = 196;
		if(selectedRow==6) row_y = 115;
	}
	//For 9*9 Sudoku
	if (GameType == 2 && PlayState == 1){
		//For Column X Co-ordinates 
		if(selectedCol==1) col_x = 155;
		if(selectedCol==2) col_x = 211;
		if(selectedCol==3) col_x = 266;
		if(selectedCol==4) col_x = 322;
		if(selectedCol==5) col_x = 377;
		if(selectedCol==6) col_x = 432;
		if(selectedCol==7) col_x = 487;
		if(selectedCol==8) col_x = 541;
		if(selectedCol==9) col_x = 595;
		//For Row Y Co-ordinates
		if(selectedRow==1) row_y = 555;
		if(selectedRow==2) row_y = 501;
		if(selectedRow==3) row_y = 445;
		if(selectedRow==4) row_y = 389;
		if(selectedRow==5) row_y = 335;
		if(selectedRow==6) row_y = 281;
		if(selectedRow==7) row_y = 226;
		if(selectedRow==8) row_y = 172;
		if(selectedRow==9) row_y = 116;
	}
}
void CellSelection(int mx, int my)
{
	if (PlayState == 0)
	{
		col_x = 0;
		row_y = 0;
		selectedCol = 0;
		selectedRow = 0;
	}
	// For 6*6 sudoku
	if ((GameType == 1 && PlayState == 1) && (mx >= 199 && mx <= 611 && my >= 115 && my <= 607))
	{
		// For Selecting Column
		if (mx >= 199 && mx <= 270)
		{
			selectedCol = 1;
		}
		if (mx >= 271 && mx <= 335)
		{
			selectedCol = 2;
		}
		if (mx >= 336 && mx <= 404)
		{
			selectedCol = 3;
		}
		if (mx >= 405 && mx <= 475)
		{
			selectedCol = 4;
		}
		if (mx >= 476 && mx <= 543)
		{
			selectedCol = 5;
		}
		if (mx >= 544 && mx <= 611)
		{
			selectedCol = 6;
		}
		// For Selecting Row
		if (my >= 526 && my <= 607)
		{
			selectedRow = 1;
		}
		if (my >= 445 && my <= 525)
		{
			selectedRow = 2;
		}
		if (my >= 361 && my <= 444)
		{
			selectedRow = 3;
		}
		if (my >= 278 && my <= 360)
		{
			selectedRow = 4;
		}
		if (my >= 196 && my <= 277)
		{
			selectedRow = 5;
		}
		if (my >= 115 && my <= 195)
		{
			selectedRow = 6;
		}
	}
	// For 9*9 sudoku
	if ((GameType == 2 && PlayState == 1) && (mx >= 155 && mx <= 650 && my >= 116 && my <= 609))
	{
		// For Selecting Column
		if (mx >= 155 && mx <= 210)
		{
			selectedCol = 1;
		}
		if (mx >= 211 && mx <= 265)
		{
			selectedCol = 2;
		}
		if (mx >= 266 && mx <= 321)
		{
			selectedCol = 3;
		}
		if (mx >= 322 && mx <= 376)
		{
			selectedCol = 4;
		}
		if (mx >= 377 && mx <= 431)
		{
			selectedCol = 5;
		}
		if (mx >= 432 && mx <= 486)
		{
			selectedCol = 6;
		}
		if (mx >= 487 && mx <= 540)
		{
			selectedCol = 7;
		}
		if (mx >= 541 && mx <= 594)
		{
			selectedCol = 8;
		}
		if (mx >= 595 && mx <= 650)
		{
			selectedCol = 9;
		}
		// For Selecting Row
		if (my >= 555 && my <= 609)
		{
			selectedRow = 1;
		}
		if (my >= 501 && my <= 554)
		{
			selectedRow = 2;
		}
		if (my >= 445 && my <= 500)
		{
			selectedRow = 3;
		}
		if (my >= 389 && my <= 444)
		{
			selectedRow = 4;
		}
		if (my >= 335 && my <= 388)
		{
			selectedRow = 5;
		}
		if (my >= 281 && my <= 334)
		{
			selectedRow = 6;
		}
		if (my >= 226 && my <= 280)
		{
			selectedRow = 7;
		}
		if (my >= 172 && my <= 225)
		{
			selectedRow = 8;
		}
		if (my >= 116 && my <= 171)
		{
			selectedRow = 9;
		}
	}
	CellLocation();
}
void CellMarking(void)
{
	iSetColor(195, 215, 234);
	if(GameType == 1){
		for(int i = 0; i<6; i++){
			for(int j = 0; j<6; j++){
				if(data6[i][j].num != 0 && data6[i][j].num == data6[selectedRow-1][selectedCol-1].num && data6[i][j].x>100){
					iFilledRectangle(data6[i][j].x, data6[i][j].y, 69, 81.33);
				}
			}
		}
	}
	if(GameType == 2){
		for(int i = 0; i<9; i++){
			for(int j = 0; j<9; j++){
				if(data9[i][j].num != 0 && data9[i][j].num == data9[selectedRow-1][selectedCol-1].num && data9[i][j].x>100){
					iFilledRectangle(data9[i][j].x, data9[i][j].y, 54.22, 53.88);
				}
			}
		}
	}
	iSetColor(151, 205, 249);
	if (col_x!=0 && row_y!=0)
	{
		if (GameType == 1 && col_x>100)
			iFilledRectangle(col_x, row_y, 69, 81.33);
		if (GameType == 2 && col_x>100)
			iFilledRectangle(col_x, row_y, 54.22, 53.88);
	}
}
void SubGridMarking(void)
{
	iSetColor(226, 235, 243);
	if (subgrid_x != 0 && subgrid_y != 0)
	{
		if (GameType == 1)
			iFilledRectangle(subgrid_x, subgrid_y, 205, 163.67);
		if (GameType == 2)
			iFilledRectangle(subgrid_x, subgrid_y, 164.5, 163.77);
	}
}
void RowMarking(void)
{
	iSetColor(226, 235, 243);
	if (row_y > 0)
	{
		if (GameType == 1)
			iFilledRectangle(200, row_y, 411, 81.33);
		if (GameType == 2)
			iFilledRectangle(155, row_y, 495, 53.88);
	}
}
void ColMarking(void)
{
	iSetColor(226, 235, 243);
	if (col_x > 0)
	{
		if (GameType == 1)
			iFilledRectangle(col_x, 115, 68, 492);
		if (GameType == 2)
			iFilledRectangle(col_x, 116, 53.88, 493);
	}
}
void mistakeCounter(void){
	if(PlayState==1){
		if(GameType==1){
			for(int i = 0; i<6; i++){
				for(int j = 0; j<6; j++){
					if(puzzle_6[i][j]!=0 && (puzzle_6[i][j]!=solve_6[i][j])) mistakes++ ;
				}
			}
		}
		if(GameType==2){
			for(int i = 0; i<9; i++){
				for(int j = 0; j<9; j++){
					if(puzzle_9[i][j]!=0 && (puzzle_9[i][j]!=solve_9[i][j])) mistakes++ ;
				}
			}
		}
	}
}
void timer(void)
{
	if (PlayState == 1)
	{
		time_s++;
	}
	else if (PlayState != 2)
	{
		time_s = 0;
	}
	minutes = time_s / 60;
	seconds = time_s % 60;
	sprintf(timeCounter,"%.2d:%.2d",minutes,seconds);
}
void selectionMover(unsigned char key){
	if(PlayState==1){
		if(GameType==1){
			if(key == GLUT_KEY_UP){
				if(selectedRow==1) selectedRow=6;
				else selectedRow--;
			}
			if(key == GLUT_KEY_DOWN){
				if(selectedRow==6) selectedRow=1;
				else selectedRow++;
			}
			if(key == GLUT_KEY_LEFT){
				if(selectedCol==1) selectedCol=6;
				else selectedCol--;
			}
			if(key == GLUT_KEY_RIGHT){
				if(selectedCol==6) selectedCol=1;
				else selectedCol++;
			}
		}
		if(GameType==2){
			if(key == GLUT_KEY_UP){
				if(selectedRow==1) selectedRow=9;
				else selectedRow--;
			}
			if(key == GLUT_KEY_DOWN){
				if(selectedRow==9) selectedRow=1;
				else selectedRow++;
			}
			if(key == GLUT_KEY_LEFT){
				if(selectedCol==1) selectedCol=9;
				else selectedCol--;
			}
			if(key == GLUT_KEY_RIGHT){
				if(selectedCol==9) selectedCol=1;
				else selectedCol++;
			}
		}
		CellLocation();
	}
}
void initialFileRead(void)
{
    FILE *templates, *solutions;

	if(PlayState!=0){
		if(GameType==1){
			if(GameDifficulty == 1){
				srand(time(NULL));
				int randnum = rand()%2;
				templates = fopen(PuzzleTemplates[randnum],"r");
				solutions = fopen(PuzzleSolves[randnum],"r");
			}
			if(GameDifficulty==2){
				templates = fopen(PuzzleTemplates[2],"r");
				solutions = fopen(PuzzleSolves[2],"r");
			}
			if(GameDifficulty==3){
				templates = fopen(PuzzleTemplates[3],"r");
				solutions = fopen(PuzzleSolves[3],"r");
			}
			for (int i = 0; i < 6; i++) {
        		for (int j = 0; j < 6; j++) {
            		fscanf(templates, "%d", &puzzle_6[i][j]);
					fscanf(solutions, "%d", &solve_6[i][j]);
        		}
    		}
    		fclose(templates);
			fclose(solutions);
			for(int i = 0; i<6; i++){
				for(int j = 0; j<6; j++){
					if(puzzle_6[i][j]!=0){
						selectedRow = i+1; selectedCol = j + 1;
						CellLocation();
						data6[i][j].x = col_x;
						data6[i][j].y = row_y;
						data6[i][j].num = puzzle_6[i][j];
						data6[i][j].initprint = 1;
					}
				}
			}
		}
	
		if(GameType==2){
			if(GameDifficulty == 1){
				templates = fopen(PuzzleTemplates[4],"r");
				solutions = fopen(PuzzleSolves[4],"r");
			}
			if(GameDifficulty==2){
				templates = fopen(PuzzleTemplates[5],"r");
				solutions = fopen(PuzzleSolves[5],"r");
			}
			if(GameDifficulty==3){
				templates = fopen(PuzzleTemplates[6],"r");
				solutions = fopen(PuzzleSolves[6],"r");
			}
			for (int i = 0; i < 9; i++) {
        		for (int j = 0; j < 9; j++) {
            		fscanf(templates, "%d", &puzzle_9[i][j]);
					fscanf(solutions, "%d", &solve_9[i][j]);
        		}
    		}
    		fclose(templates);
			fclose(solutions);
			for(int i = 0; i<9; i++){
				for(int j = 0; j<9; j++){
					if(puzzle_9[i][j]!=0){
						selectedRow = i+1; selectedCol = j + 1;
						CellLocation();
						data9[i][j].x = col_x;
						data9[i][j].y = row_y;
						data9[i][j].num = puzzle_9[i][j];
						data9[i][j].initprint = 1;
					}
				}
			}
		}
		
		if (templates == NULL)
		{
			printf("Error opening template file\n");
			return;
		}
		if (solutions == NULL)
		{
			printf("Error opening solution file\n");
			return;
		}	
	}
}
void initialTempPrint(void){
	if(PlayState==1){
		//For 6*6 sudoku
		if(GameType == 1){
			for(int i = 0; i<6; i++){
				for(int j = 0; j<6; j++){
					if(data6[i][j].num!=0){
						char s[2];
						sprintf(s,"%d",data6[i][j].num);
						iSetColor(0,0,0);
						iText(data6[i][j].x+30,data6[i][j].y+30,s,GLUT_BITMAP_TIMES_ROMAN_24);
					}
				}
			}
		}
		//For 9*9 sudoku
		if(GameType == 2){
			for(int i = 0; i<9; i++){
				for(int j = 0; j<9; j++){
					if(data9[i][j].num!=0){
						char s[2];
						sprintf(s,"%d",data9[i][j].num);
						iSetColor(0,0,0);
						iText(data9[i][j].x+20,data9[i][j].y+20,s,GLUT_BITMAP_TIMES_ROMAN_24);
					}
				}
			}
		}
	}
	
}
void StructFlush(void){
	if(PlayState==0){
		for(int i = 0; i<6; i++){
			for(int j = 0; j<6; j++){
				data6[i][j].num = 0;
			}
		}
		for(int i = 0; i<9; i++){
			for(int j = 0; j<9; j++){
				data9[i][j].num = 0;
			}
		}
	}
}
void takeInput(unsigned char key){
	if(GameType == 1 && PlayState == 1){
		if((key >= '1' && key <= '6') && puzzle_6[selectedRow-1][selectedCol-1]!=solve_6[selectedRow-1][selectedCol-1]){
			int digit = key - '0';
			puzzle_6[selectedRow-1][selectedCol-1] = digit;
			data6[selectedRow-1][selectedCol-1].x = col_x;
			data6[selectedRow-1][selectedCol-1].y = row_y;
			data6[selectedRow-1][selectedCol-1].num = puzzle_6[selectedRow-1][selectedCol-1];
			data6[selectedRow-1][selectedCol-1].initprint = 0;
		}
	}
	if(GameType == 2 && PlayState == 1){
		if((key >= '1' && key <= '9') && puzzle_9[selectedRow-1][selectedCol-1]!=solve_9[selectedRow-1][selectedCol-1]){
			int digit = key - '0';
			puzzle_9[selectedRow-1][selectedCol-1] = digit;
			data9[selectedRow-1][selectedCol-1].x = col_x;
			data9[selectedRow-1][selectedCol-1].y = row_y;
			data9[selectedRow-1][selectedCol-1].num = puzzle_9[selectedRow-1][selectedCol-1];
			data9[selectedRow-1][selectedCol-1].initprint = 0;
		}
	}
}
void printNumbers(void){
	if(PlayState == 1){
		if(GameType == 1){
			for(int i = 0; i<6; i++){
				for(int j = 0; j<6; j++){
					if(data6[i][j].num!=0 && data6[i][j].initprint==0){
						char s[2];
						sprintf(s,"%d",data6[i][j].num);
						if(puzzle_6[i][j]==solve_6[i][j]) iSetColor(50,90,175);
						if(puzzle_6[i][j]!=solve_6[i][j]) iSetColor(229,92,108);
						iText(data6[i][j].x+30,data6[i][j].y+30,s,GLUT_BITMAP_TIMES_ROMAN_24);
					}
				}
			}
		}
		if(GameType == 2){
			for(int i = 0; i<9; i++){
				for(int j = 0; j<9; j++){
					if(data9[i][j].num!=0 && data9[i][j].initprint==0){
						char s[2];
						sprintf(s,"%d",data9[i][j].num);
						if(puzzle_9[i][j]!=solve_9[i][j]) iSetColor(229,92,108);
						if(puzzle_9[i][j]==solve_9[i][j]) iSetColor(50,90,175);				
						iText(data9[i][j].x+20,data9[i][j].y+20,s,GLUT_BITMAP_TIMES_ROMAN_24);
					}
				}
			}
		}
	}
}
int gameEnd(void){
	if(PlayState==1){
		int zeroCount = 0;
		if(GameType==1){
			for(int i = 0; i<6; i++){
				for(int j = 0; j<6; j++){
					if(puzzle_6[i][j]==0){
						zeroCount++;
						printf("%d\n",zeroCount);
					}
				}
			}
			printf("final %d\n",zeroCount);
		}
		if(GameType==2){
			for(int i = 0; i<9; i++){
				for(int j = 0; j<9; j++){
					if(puzzle_9[i][j]==0){
						zeroCount++;
					}
				}
			}			
		}
		if(zeroCount==0) return 1;
		else return 0;
	}
}

/*
	function iDraw() is called again and again by the system.

	*/

void iDraw()
{
	// place your drawing codes here
	iClear();
	HomePage();
	StructFlush();
	if(PlayState!=0){
		if(puzzleLoaded == 0){
			initialFileRead();
			puzzleLoaded = 1;
		}
	}
	if(PlayState == 0){
		puzzleLoaded = 0;
		mistakes = 0;
	}
	if (PlayState == 1 || PlayState==3)
	{
		iShowBMP(0, 0, PlayPic[0]);
		PlayStateText();
		SubGridMarking();
		RowMarking();
		ColMarking();
		CellMarking();
		if(puzzleLoaded==1){
			initialTempPrint();
		}
		if (GameType == 1)
		{
			iShowBMP2(195, 110, "asset\\6x6_sudoku.bmp", 0);
			printNumbers();
		}
		if (GameType == 2)
		{
			iShowBMP2(150, 110, "asset\\9x9_sudoku_clear.bmp", 0);
			printNumbers();
		}
	}
	if (PlayState == 2)
	{
		iShowBMP(0, 0, PlayPic[1]);
		iShowBMP2(30, 690, "asset\\home_button.bmp", 0);
	}
	if(PlayState == 3){
		iShowBMP(20,202,PlayPic[2]);
		iShowBMP2(620, 690, "asset\\home_button.bmp", 0);
	}
	MusicLogo();
	if (MenuState != 0 && PlayState == 0)
		iShowBMP2(40, 704, "asset\\backbutton.bmp", 0);
	Tickmark();
}
/*
	function iMouseMove() is called when the user presses and drags the mouse.
	(mx, my) is the position where the mouse pointer is.
	*/
void iMouseMove(int mx, int my)
{
	// place your codes here
}

/*
	function iMouse() is called when the user presses/releases the mouse.
	(mx, my) is the position where the mouse pointer is.
	*/
void iMouse(int button, int state, int mx, int my)
{
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		MenuButtons(mx, my);
		BackButton(mx, my);
		NewGameButtons(mx, my);
		PauseMenuButtons(mx, my);
		MusicButton(mx, my);
		if (PlayState == 1 && mx >= 4 && mx <= 80 && my >= 709 && my <= 783)
			PlayState = 2; // Pause button
		CellSelection(mx, my);
		SubGridSelection(mx, my);
	}
	if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
	{
		// place your codes here
		printf("%d  %d\n", mx, my);
	}
}

/*
	function iKeyboard() is called whenever the user hits a key in keyboard.
	key- holds the ASCII value of the key pressed.
	*/
void iKeyboard(unsigned char key)
{
	if (key == 27)
	{
		exit(0); // 27 is ascii for esc, '\r' for enter
	}
	if (key == 'm')
	{
		music = !music;
		musicplay(music);
	}
	if (key == 'p')
	{
		if (PlayState == 1)
			PlayState = 2;
		else if (PlayState == 2)
			PlayState = 1;
	}
	takeInput(key);
	mistakeCounter();
	FinishCounter = gameEnd();
	if(FinishCounter==1){
		PlayState = 3;
	}
	// place your codes for other keys here
}
/*
	function iSpecialKeyboard() is called whenver user hits special keys like-
	function keys, home, end, pg up, pg down, arraows etc. you have to use
	appropriate constants to detect them. A list is:
	GLUT_KEY_F1, GLUT_KEY_F2, GLUT_KEY_F3, GLUT_KEY_F4, GLUT_KEY_F5, GLUT_KEY_F6,
	GLUT_KEY_F7, GLUT_KEY_F8, GLUT_KEY_F9, GLUT_KEY_F10, GLUT_KEY_F11, GLUT_KEY_F12,
	GLUT_KEY_LEFT, GLUT_KEY_UP, GLUT_KEY_RIGHT, GLUT_KEY_DOWN, GLUT_KEY_PAGE UP,
	GLUT_KEY_PAGE DOWN, GLUT_KEY_HOME, GLUT_KEY_END, GLUT_KEY_INSERT
	*/
void iSpecialKeyboard(unsigned char key)
{

	/*if (key == GLUT_KEY_END) {
		exit(0);
	}*/
	if (key == GLUT_KEY_HOME)
	{
		MenuState = 0;
		PlayState = 0;
		GameType = 0;
		GameDifficulty = 0;
	}
	selectionMover(key);
	// place your codes for other keys here
}

int main()
{
	// place your own initialization codes here.
	int t = iSetTimer(1000, timer);
	musicplay(music);
	iInitialize(WINDOW_WIDTH, WINDOW_HEIGHT, "SUDOKU MANIA");
	return 0;
}

