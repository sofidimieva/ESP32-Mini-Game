#include "Globals.h"
#include "MemoryGame.h"
#include "SystemUI.h" 

int sequence[100]; 
int currentLevel = 0;
int inputStep = 0;
bool showingSequence = false;

void startNewGame() {
  currentLevel = 1;
  score = 0;
  sequence[0] = random(0, 4); 
  showingSequence = true;
  currentMode = MODE_MEMORY;
  currentState = STATE_PLAYING_MEMORY;
}
void runGame() {
  if (showingSequence) {
    display.setTextSize(2);
    display.setCursor(15, 25);
    display.println(F("WATCH..."));
    display.display();
    delay(1000);

    for (int i = 0; i < currentLevel; i++) {
      int led = sequence[i];
      digitalWrite(ledPins[led], HIGH);
      delay(500);
      digitalWrite(ledPins[led], LOW);
      delay(250);
    }
    
    showingSequence = false;
    inputStep = 0;
  } else {
    display.setTextSize(2);
    display.setCursor(15, 25);
    display.println(F("YOUR TURN"));

    int pressedButton = getButtonPressed();
    if (pressedButton != -1) {
      digitalWrite(ledPins[pressedButton], HIGH);
      delay(300);
      digitalWrite(ledPins[pressedButton], LOW);

      if (pressedButton == sequence[inputStep]) {
        inputStep++;
        if (inputStep == currentLevel) {
          score = currentLevel;
          currentLevel++;
          sequence[currentLevel - 1] = random(0, 4); 
          showingSequence = true;
          delay(500);
        }
      } else {
        currentState = STATE_GAME_OVER;
      }
    }
  }
}