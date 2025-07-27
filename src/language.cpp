#include <language.h>

#define CHECK(x, y, z, d) x == y ? z : d

void Language::changeLanguage(lang newll) {
    this->ll = newll;
}

String Language::clockMode(){
    return CHECK(this->ll, lang::ENGLISH, "Clock Mode", CHECK(this->ll, lang::TURKISH, "Zaman Modu", "Clock Mode"));
}

String Language::stopwatchMode() {
    return CHECK(this->ll, lang::ENGLISH, "Stopwatch Mode", CHECK(this->ll, lang::TURKISH, "Kronometre Modu", "Clock Mode"));
}

String Language::timerMode() {
    return CHECK(this->ll, lang::ENGLISH, "Timer Mode", CHECK(this->ll, lang::TURKISH, "Zamanlayici Modu", "Timer Mode"));
}

int Language::timeCursor() {
    return CHECK(this->ll, lang::ENGLISH, 6, CHECK(this->ll, lang::TURKISH, 7, 6));
}

String Language::time() {
    return CHECK(this->ll, lang::ENGLISH, "TIME: ", CHECK(this->ll, lang::TURKISH, "ZAMAN: ", "TIME: "));
}

String Language::stopwatch() {
    return CHECK(this->ll, lang::ENGLISH, "STOPWATCH:", CHECK(this->ll, lang::TURKISH, "KRONOMETRE:", "STOPWATCH:"));
}

String Language::timer() {
    return CHECK(this->ll, lang::ENGLISH, "TIMER:", CHECK(this->ll, lang::TURKISH, "ZAMANLAYICI:", "TIMER:"));
}

String Language::run() {
    return CHECK(this->ll, lang::ENGLISH, " RUN", CHECK(this->ll, lang::TURKISH, " CALIS", " RUN"));
}

String Language::stop() {
    return CHECK(this->ll, lang::ENGLISH, " STOP", CHECK(this->ll, lang::TURKISH, " DURDU", " STOP"));
}

String Language::set() {
    return CHECK(this->ll, lang::ENGLISH, " SET", CHECK(this->ll, lang::TURKISH, " AYARLA", " SET"));
}

String Language::timesUp() {
    return CHECK(this->ll, lang::ENGLISH, "TIME'S UP!", CHECK(this->ll, lang::TURKISH, "ZAMAN DOLDU!", "TIME'S UP!"));
}

String Language::pressOkBack() {
    return CHECK(this->ll, lang::ENGLISH, "Press OK/BACK", CHECK(this->ll, lang::TURKISH, "OK/GERI Bas", "Press OK/BACK"));
}
