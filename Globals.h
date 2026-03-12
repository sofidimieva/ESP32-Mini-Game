#ifndef GLOBALS_H
#define GLOBALS_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

const int ledPins[] = {32, 25, 26, 27};
const int buttonPins[] = {19, 18, 17, 16};

extern Adafruit_SSD1306 display;
extern Preferences preferences;

// Added STATE_SPLASH as the very first state!
enum GameState { STATE_SPLASH, STATE_MENU, STATE_PLAYING_MEMORY, STATE_PLAYING_REACTION, STATE_GAME_OVER, STATE_NAME_ENTRY, STATE_LEADERBOARD };
extern GameState currentState;

enum GameMode { MODE_MEMORY, MODE_REACTION };
extern GameMode currentMode;

struct HighScore {
  char name[4];
  int score;
};

extern HighScore memoryScores[3];
extern HighScore reactionScores[3]; 
extern int score;

// Announce the camel graphic exists
extern const unsigned char camel_bitmap[];
extern const unsigned char poison_bottle[];


#endif