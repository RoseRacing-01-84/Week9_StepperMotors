#include <Arduino.h>
#include "Stepper.h"

Stepper xAxis = Stepper(5, 4, 3, 2, 12);
Stepper yAxis = Stepper(6, 7, 10, 9, 8);

void drawLine(int Xinitial, int Yinitial, int Xfinal, int Yfinal) {
  int x0 = Xinitial;
  int y0 = Yinitial;
  int x1 = Xfinal;
  int y1 = Yfinal;

  int dx = abs(x1 - x0);
  int sx = (x0 < x1) ? 1 : -1;
  int dy = -abs(y1 - y0);
  int sy = (y0 < y1) ? 1 : -1;
  int err = dx + dy; // error term

  while (true) {
    // move steppers to the current integer coordinate
    xAxis.moveToBlocking(x0);
    yAxis.moveToBlocking(y0);

    if (x0 == x1 && y0 == y1) break; 
    int e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x0 += sx;
    }
    if (e2 <= dx) {
      err += dx;
      y0 += sy;
    }
  }
}

int Xpositions[] = {700, 500, 600, 600, 500, 700, 700, 500, 500, 500, 600, 600, 600, 700, 700, 500, 500, 500, 700, 700, 500, 500, 500, 700, 700,  600, 500, 600, 700, 700, 450, 450, 250, 300, 250, 450, 450, 350, 250, 350, 450, 450, 250, 450, 400, 350, 250, 350, 450, 450, 250, 250, 250, 450, 450, 250,  350, 450, 450};
int Ypositions[] = {100, 100, 100, 200, 200, 200, 300, 300, 400, 300, 300, 400, 300, 300, 500, 500, 600, 500, 500, 700, 700, 800, 700, 700, 950, 1000, 950, 900, 950,  50,  50, 100, 100, 150, 200, 200, 350, 400, 350, 300, 350, 500, 500, 500, 600, 500, 600, 500, 500, 700, 700, 800, 700, 700, 900, 900, 1000, 900, 900};
int i = 1;

void setup() {
  xAxis.begin();
  xAxis.enable();
  xAxis.homeBlocking();                                                        
  yAxis.begin();
  yAxis.enable();
  yAxis.homeBlocking();
  delay(2000);
  xAxis.moveToBlocking(700);
  yAxis.moveToBlocking(100);
}


void loop() {
  drawLine(Xpositions[i-1],Ypositions[i-1],Xpositions[i],Ypositions[i]);

  i = i + 1;
  if (i > 58) {
    i = 58;
  }
}