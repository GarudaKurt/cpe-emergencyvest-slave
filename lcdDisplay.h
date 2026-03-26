#ifndef __LCDDISPLAY__H
#define __LCDDISPLAY__H

class LCDDISPLAY {
  public:
    LCDDISPLAY();
    void initLCD();
    void showDisplay(float mq135, float mq7, float dust, float temp);
    void warnDisplay(const char * message);
};

#endif