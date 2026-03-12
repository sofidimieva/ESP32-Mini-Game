#include "Globals.h"
#include "SystemUI.h"
#include "MemoryGame.h" 
#include "ReactionGame.h"

char currentName[4] = "AAA";
int nameIndex = 0;
int menuSelection = 0; 

int getButtonPressed() {
  for (int i = 0; i < 4; i++) {
    if (digitalRead(buttonPins[i]) == LOW) return i;
  }
  return -1; 
}
void runSplash() {
  display.drawBitmap(32, 8, camel_bitmap, 64, 64, SSD1306_WHITE);
  
  display.display();
  
  delay(2500); 
  
  // Automatically boot into the main menu
  currentState = STATE_MENU;
}
void runMenu() {
  display.setTextSize(1);
  display.setCursor(10, 5);
  display.println(F("--- CHOOSE GAME ---"));
  
  if(menuSelection == 0) display.print(F("> ")); else display.print(F("  "));
  display.println(F("MEMORY"));
  
  if(menuSelection == 1) display.print(F("> ")); else display.print(F("  "));
  display.println(F("REACTION TIME"));

  display.setCursor(0, 50);
  display.println(F("blue to start"));

  if (digitalRead(buttonPins[0]) == LOW) { menuSelection = 0; delay(200); }
  if (digitalRead(buttonPins[1]) == LOW) { menuSelection = 1; delay(200); }
  
  if (digitalRead(buttonPins[2]) == LOW) { 
    delay(300); 
    if (menuSelection == 0) startNewGame(); 
    else startReactionGame();               
  }
}

void runGameOver() {
  // 'static' means these variables won't get deleted when the loop restarts
  static unsigned long deadTime = 0;
  static bool justDied = true;

  // If this is the very first frame of the Game Over screen, start the stopwatch
  if (justDied) {
    deadTime = millis();
    justDied = false;
  }

  // Phase 1: If it has been LESS than 2 seconds (2000ms), show the Poison Bottle
  if (millis() - deadTime < 2000) {
    // Y is set to 0 so the 64px image perfectly fits the screen
    display.drawBitmap(32, 0, poison_bottle, 64, 64, SSD1306_WHITE);
  } 
  // Phase 2: 2 seconds have passed! Show the text menu.
  else {
    display.setTextSize(2);
    display.setCursor(10, 5);
    display.println(F("GAME OVER"));
    
    display.setTextSize(1);
    display.setCursor(10, 30);
    
    // Format the score properly
    if (currentMode == MODE_MEMORY) {
      display.print(F("Score: "));
      display.println(score);
    } else {
      display.print(F("Time: "));
      display.print(score / 1000.0); 
      display.println(F("s"));
    }

    display.setCursor(0, 50);
    display.println(F("Blue to continue"));

    // Check the button (This now works instantly because there is no delay()!)
    if (digitalRead(buttonPins[2]) == LOW) {
      delay(300); // Small debounce
      justDied = true; // RESET our stopwatch trigger for the next time we die!
      
      // Check High Score logic
      bool isNewHighScore = false;
      if (currentMode == MODE_MEMORY && score > memoryScores[2].score) {
        isNewHighScore = true;
      } else if (currentMode == MODE_REACTION && score < reactionScores[2].score) {
        isNewHighScore = true;
      }

      if (isNewHighScore) {
        currentState = STATE_NAME_ENTRY;
        currentName[0] = 'A'; currentName[1] = 'A'; currentName[2] = 'A';
        nameIndex = 0;
      } else {
        currentState = STATE_LEADERBOARD;
      }
    }
  }
}

void runNameEntry() {
  display.setTextSize(1);
  display.setCursor(10, 5);
  display.println(F("NEW HIGH SCORE!"));
  
  display.setTextSize(2);
  display.setCursor(40, 25);
  display.print(currentName);
  
  display.setTextSize(1);
  display.setCursor(0, 50);
  display.println(F("green to save"));

  if (digitalRead(buttonPins[0]) == LOW) { 
    currentName[nameIndex]--;
    if(currentName[nameIndex] < 'A') currentName[nameIndex] = 'Z';
    delay(200);
  }
  if (digitalRead(buttonPins[1]) == LOW) { 
    currentName[nameIndex]++;
    if(currentName[nameIndex] > 'Z') currentName[nameIndex] = 'A';
    delay(200);
  }
  if (digitalRead(buttonPins[2]) == LOW) { 
    nameIndex++;
    if(nameIndex > 2) nameIndex = 0;
    delay(200);
  }
  if (digitalRead(buttonPins[3]) == LOW) { 
    saveHighScore(currentName, score);
    currentState = STATE_LEADERBOARD;
    delay(300);
  }
}

void runLeaderboard() {
  display.setTextSize(1);
  display.setCursor(0, 5);
  
  if (currentMode == MODE_MEMORY) display.println(F("TOP MEMORY SCORES"));
  else display.println(F("TOP REACTION TIMES"));

  for (int i = 0; i < 3; i++) {
    display.setCursor(10, 20 + (i * 12));
    display.print(i + 1);
    display.print(F(". "));
    
    if (currentMode == MODE_MEMORY) {
      display.print(memoryScores[i].name);
      display.print(F(" - "));
      display.println(memoryScores[i].score);
    } else {
      display.print(reactionScores[i].name);
      display.print(F(" - "));
      display.print(reactionScores[i].score / 1000.0);
      display.println(F("s"));
    }
  }
  
  display.setCursor(0, 55);
  display.println(F("blue for menu"));

  if (digitalRead(buttonPins[2]) == LOW) {
    currentState = STATE_MENU;
    delay(300);
  }
}

void loadHighScores() {
  for (int i = 0; i < 3; i++) {
    String mName = preferences.getString(("m_name" + String(i)).c_str(), "---");
    mName.toCharArray(memoryScores[i].name, 4);
    memoryScores[i].score = preferences.getInt(("m_scr" + String(i)).c_str(), 0);

    String rName = preferences.getString(("r_name" + String(i)).c_str(), "---");
    rName.toCharArray(reactionScores[i].name, 4);
    reactionScores[i].score = preferences.getInt(("r_scr" + String(i)).c_str(), 99999); 
  }
}

void saveHighScore(char* name, int newScore) {
  HighScore* targetArray = (currentMode == MODE_MEMORY) ? memoryScores : reactionScores;
  String prefix = (currentMode == MODE_MEMORY) ? "m_" : "r_";

  for (int i = 0; i < 3; i++) {
    bool beatScore = (currentMode == MODE_MEMORY) ? (newScore > targetArray[i].score) : (newScore < targetArray[i].score);
    
    if (beatScore) {
      for (int j = 2; j > i; j--) targetArray[j] = targetArray[j - 1];
      strcpy(targetArray[i].name, name);
      targetArray[i].score = newScore;
      break;
    }
  }
  
  for (int i = 0; i < 3; i++) {
    preferences.putString((prefix + "name" + String(i)).c_str(), targetArray[i].name);
    preferences.putInt((prefix + "scr" + String(i)).c_str(), targetArray[i].score);
  }
}