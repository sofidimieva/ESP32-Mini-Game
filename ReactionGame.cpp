#include "Globals.h"
#include "ReactionGame.h"
#include "SystemUI.h"

int reactionRound = 0;
unsigned long ledTurnedOnAt = 0;
int targetLed = -1;
bool waitingForLed = true;
unsigned long nextLedTime = 0;

void startReactionGame() {
  reactionRound = 0;
  score = 0; 
  currentMode = MODE_REACTION;
  waitingForLed = true;
  nextLedTime = millis() + random(1000, 3000); 
  currentState = STATE_PLAYING_REACTION;
}

void runReactionGame() {
  if (reactionRound >= 10) {
    currentState = STATE_GAME_OVER;
    return;
  }

  if (waitingForLed) {
    display.setTextSize(2);
    display.setCursor(20, 25);
    display.println(F("WAIT..."));
    
    if (millis() >= nextLedTime) {
      targetLed = random(0, 4);
      digitalWrite(ledPins[targetLed], HIGH);
      ledTurnedOnAt = millis();
      waitingForLed = false;
    }
  } else {
    display.setTextSize(2);
    display.setCursor(20, 25);
    display.println(F("REACT!"));

    int btn = getButtonPressed();
    if (btn != -1) {
      digitalWrite(ledPins[targetLed], LOW); 
      
      if (btn == targetLed) {
        score += (millis() - ledTurnedOnAt); 
      } else {
        score += 3000; 
      }
      
      reactionRound++;
      waitingForLed = true;
      nextLedTime = millis() + random(500, 2500);
      delay(200); 
    }
  }
}