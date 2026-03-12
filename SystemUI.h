#ifndef SYSTEM_UI_H
#define SYSTEM_UI_H

void runSplash();
void runMenu();
void runGameOver();
void runNameEntry();
void runLeaderboard();
void loadHighScores();
void saveHighScore(char* name, int newScore);
int getButtonPressed(); 

#endif