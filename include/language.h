#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <Arduino.h>

enum lang {
    TURKISH,
    ENGLISH
};

class Language {
private:
    lang ll;
public:
    explicit Language(lang ll) {
        this->ll = ll;
    }

    void changeLanguage(lang newll);

    String clockMode();
    String stopwatchMode();
    String timerMode();

    String time();
    String stopwatch();
    String timer();

    String run();
    String stop();
    String set();

    String timesUp();
    String pressOkBack();

    int timeCursor();
};

#endif // LANGUAGE_H