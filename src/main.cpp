/*
  IR Remote Controlled Clock with Stopwatch and Timer

  This project aims to create a versatile clock system using an Arduino,
  an I2C LCD, and an IR remote. It will display the current time,
  and also feature a stopwatch and a countdown timer, all controllable
  via an IR remote.

  Author: Berke Avci
  License: GPL-3.0-or-later
*/

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <IRremote.h>
#include <IRButtons.h>
#include <language.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

enum Mode {
  CLOCK_MODE,
  STOPWATCH_MODE,
  TIMER_MODE,
  WELCOME_MODE,
  TIMER_ALERT_MODE
};

Mode currentSystemMode = WELCOME_MODE;
unsigned long previousMillis = 0;
const long interval = 1000;

int clockSeconds = 0;
int clockMinutes = 0;
int clockHours = 0;

int stopwatchSeconds = 0;
int stopwatchMinutes = 0;
int stopwatchHours = 0;
bool stopwatchRunning = false;

int timerSeconds = 0;
int timerMinutes = 0;
int timerHours = 0;
bool timerRunning = false;
const unsigned long timerDefaultDurationMinutes = 5;

bool isBegin = true;
int welBeg = 0;

String currentCode, lastValidCode;

lang ll = lang::TURKISH;
Language language(ll);

const int buzzerPin = 8;

void setup() {
  lcd.begin();
  lcd.backlight();
  IrReceiver.begin(A0, 0);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentSystemMode == WELCOME_MODE) {
    if (isBegin) {
      lcd.setCursor(4, 0);
      lcd.print("Merhaba");
      delay(1000);
      lcd.clear();
      delay(700);
      welBeg++;
    }

    if (welBeg >= 3) {
      isBegin = false;
      currentSystemMode = CLOCK_MODE;
      lcd.clear();
      lcd.print(language.clockMode());
      delay(1000);
    }
  }

  if (IrReceiver.decode()) {
    isBegin = false;
    currentCode = String(IrReceiver.decodedIRData.decodedRawData, HEX);

    if (currentCode != "0") {
      lastValidCode = currentCode;
    } else {
      currentCode = lastValidCode;
    }

    currentCode.toUpperCase();

    if (currentCode == button1) {
      currentSystemMode = CLOCK_MODE;
      lcd.clear();
      lcd.print(language.clockMode());
      noTone(buzzerPin);
    } else if (currentCode == button2) {
      currentSystemMode = STOPWATCH_MODE;
      lcd.clear();
      lcd.print(language.stopwatchMode());
      stopwatchRunning = false;
      stopwatchSeconds = 0;
      stopwatchMinutes = 0;
      stopwatchHours = 0;
      noTone(buzzerPin);
    } else if (currentCode == button3) {
      currentSystemMode = TIMER_MODE;
      lcd.clear();
      lcd.print(language.timerMode());
      timerRunning = false;
      timerHours = 0;
      timerMinutes = timerDefaultDurationMinutes;
      timerSeconds = 0;
      noTone(buzzerPin);
    } else if (currentCode == buttonOK) {
      if (currentSystemMode == STOPWATCH_MODE) {
        stopwatchRunning = !stopwatchRunning;
      } else if (currentSystemMode == TIMER_MODE) {
        timerRunning = !timerRunning;
      } else if (currentSystemMode == TIMER_ALERT_MODE) {
        noTone(buzzerPin);
        currentSystemMode = TIMER_MODE;
        lcd.clear();
        lcd.print(language.timerMode());
        timerHours = 0;
        timerMinutes = timerDefaultDurationMinutes;
        timerSeconds = 0;
        timerRunning = false;
      }
    } else if (currentCode == buttonBack) {
      if (currentSystemMode == STOPWATCH_MODE) {
        stopwatchSeconds = 0;
        stopwatchMinutes = 0;
        stopwatchHours = 0;
        stopwatchRunning = false;
      } else if (currentSystemMode == TIMER_MODE) {
        timerSeconds = 0;
        timerMinutes = timerDefaultDurationMinutes;
        timerHours = 0;
        timerRunning = false;
      } else if (currentSystemMode == TIMER_ALERT_MODE) {
        noTone(buzzerPin);
        currentSystemMode = TIMER_MODE;
        lcd.clear();
        lcd.print(language.timerMode());
        timerHours = 0;
        timerMinutes = timerDefaultDurationMinutes;
        timerSeconds = 0;
        timerRunning = false;
      }
    } else if (currentCode == buttonUp) {
      if (currentSystemMode == TIMER_MODE && !timerRunning) {
        timerMinutes++;
        if (timerMinutes >= 60) {
          timerMinutes = 0;
          timerHours++;
          if (timerHours >= 24) timerHours = 0;
        }
      }
    } else if (currentCode == buttonDown) {
      if (currentSystemMode == TIMER_MODE && !timerRunning) {
        timerMinutes--;
        if (timerMinutes < 0) {
          timerMinutes = 59;
          timerHours--;
          if (timerHours < 0) timerHours = 23;
        }
      }
    } else if (currentCode == buttonLeft) {
      language.changeLanguage(lang::TURKISH);
    } else if (currentCode == buttonRight) {
      language.changeLanguage(lang::ENGLISH);
    }

    IrReceiver.resume();
    delay(200);
  }

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    if (currentSystemMode == CLOCK_MODE) {
      clockSeconds++;
      if (clockSeconds >= 60) {
        clockMinutes++;
        clockSeconds = 0;
      }
      if (clockMinutes >= 60) {
        clockHours++;
        clockMinutes = 0;
      }
      if (clockHours >= 24) {
        clockHours = 0;
      }
      lcd.setCursor(0, 0);
      lcd.print(language.time());
      char timeStr[9];
      sprintf(timeStr, "%02d:%02d:%02d", clockHours, clockMinutes, clockSeconds);
      lcd.setCursor(language.timeCursor(), 0); // lcd.setCursor(8, 0); for Turkish
      lcd.print(timeStr);
      lcd.print("     ");
      lcd.setCursor(0, 1);
      lcd.print("             ");
    }

    else if (currentSystemMode == STOPWATCH_MODE) {
      if (stopwatchRunning) {
        stopwatchSeconds++;
        if (stopwatchSeconds >= 60) {
          stopwatchMinutes++;
          stopwatchSeconds = 0;
        }
        if (stopwatchMinutes >= 60) {
          stopwatchHours++;
          stopwatchMinutes = 0;
        }
        if (stopwatchHours >= 24) {
          stopwatchHours = 0;
          stopwatchMinutes = 0;
          stopwatchSeconds = 0;
          stopwatchRunning = false;
        }
      }
      lcd.setCursor(0, 0);
      lcd.print(language.stopwatch());
      char swTimeStr[9];
      sprintf(swTimeStr, "%02d:%02d:%02d", stopwatchHours, stopwatchMinutes, stopwatchSeconds);
      lcd.setCursor(0, 1);
      lcd.print(swTimeStr);
      lcd.print(stopwatchRunning ? language.run() : language.stop());
      lcd.print("   ");
    }

    else if (currentSystemMode == TIMER_MODE) {
      if (timerRunning) {
        if (timerHours == 0 && timerMinutes == 0 && timerSeconds == 0) {
          timerRunning = false;
          currentSystemMode = TIMER_ALERT_MODE;
          tone(buzzerPin, 336);
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print(language.timesUp());
          lcd.setCursor(0, 1);
          lcd.print(language.pressOkBack());
        } else {
          timerSeconds--;
          if (timerSeconds < 0) {
            timerSeconds = 59;
            timerMinutes--;
            if (timerMinutes < 0) {
              timerMinutes = 59;
              timerHours--;
              if (timerHours < 0) {
                timerHours = 0;
                timerMinutes = 0;
                timerSeconds = 0;
                timerRunning = false;
              }
            }
          }
        }
      }

      if (currentSystemMode == TIMER_MODE) {
        lcd.setCursor(0, 0);
        lcd.print(language.timer());
        char tmTimeStr[9];
        sprintf(tmTimeStr, "%02d:%02d:%02d", timerHours, timerMinutes, timerSeconds);
        lcd.setCursor(0, 1);
        lcd.print(tmTimeStr);
        lcd.print(timerRunning ? language.run() : language.set());
        lcd.print("   ");
      }
    }

    else if (currentSystemMode == TIMER_ALERT_MODE) {
    }
  }
}