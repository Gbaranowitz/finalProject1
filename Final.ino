#include <M5Core2.h>

int awayScore = 0;
int homeScore = 0;
int quarter = 1;       
bool activeTeam = 0;   
String awayName = "Away";
String homeName = "Home";

struct StatButton {
  int x, y, w, h;
  String label;
  int value;  
};

// ----- Buttons -----
StatButton tdBtn      = {20,  80, 90, 40, "TD+XP", 7};
StatButton fgBtn      = {120, 80, 90, 40, "FG",    3};
StatButton safetyBtn  = {220, 80, 90, 40, "Safety",2};

StatButton xpBtn      = {20,  130, 90, 40, "XP",    1};
StatButton twoPtBtn   = {120, 130, 90, 40, "2Pt",   2};
StatButton minusBtn   = {220, 130, 90, 40, "-1",   -1};

StatButton swapBtn    = {20,  200, 90, 40, "Swap",  0};
StatButton resetBtn   = {120, 200, 190, 40, "Reset Game", 0};
StatButton prevQtrBtn = {20,  260, 90, 40, "Prev Qtr", 0};
StatButton nextQtrBtn = {220, 260, 90, 40, "Next Qtr", 0};

StatButton awayNameBtn = {20, 20, 120, 25, "AwayName", 0};
StatButton homeNameBtn = {200, 20, 120, 25, "HomeName", 0};

void drawScoreboard() {
  M5.Lcd.fillScreen(BLACK);

  M5.Lcd.setTextColor(WHITE, BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(awayNameBtn.x, awayNameBtn.y);
  M5.Lcd.printf("%s: %d", awayName.c_str(), awayScore);

  M5.Lcd.setCursor(homeNameBtn.x, homeNameBtn.y);
  M5.Lcd.printf("%s: %d", homeName.c_str(), homeScore);

  M5.Lcd.setCursor(120, 50);
  M5.Lcd.printf("Quarter: %d", quarter);


  drawButton(tdBtn,   GREEN);
  drawButton(fgBtn,   BLUE);
  drawButton(safetyBtn, RED);
  drawButton(xpBtn,   CYAN);
  drawButton(twoPtBtn,MAGENTA);
  drawButton(minusBtn,ORANGE);
  drawButton(swapBtn, BLACK);
  drawButton(resetBtn, DARKGREEN);
  drawButton(prevQtrBtn, DARKCYAN);
  drawButton(nextQtrBtn, DARKCYAN);

  // Active team indicator
  M5.Lcd.setCursor(100, 320);
  if (activeTeam == 0) {
    M5.Lcd.printf("Active: %s", awayName.c_str());
  } else {
    M5.Lcd.printf("Active: %s", homeName.c_str());
  }
}

void drawButton(StatButton b, uint16_t color) {
  M5.Lcd.fillRect(b.x, b.y, b.w, b.h, color);
  M5.Lcd.setTextColor(WHITE, color);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(b.x + 5, b.y + 10);
  M5.Lcd.print(b.label);
}

// ----- Handle Touch -----
bool pressed(StatButton b, int tx, int ty) {
  return (tx > b.x && tx < b.x + b.w && ty > b.y && ty < b.y + b.h);
}

void setup() {
  M5.begin();
  M5.Axp.SetLcdVoltage(2800);
  drawScoreboard();
}

void loop() {
  M5.update();

  if (M5.Touch.ispressed()) {
    TouchPoint_t t = M5.Touch.getPressPoint();

    // Team name editing
    if (pressed(awayNameBtn, t.x, t.y)) {
      awayName = getTextInput("Enter Away Team");
    }
    if (pressed(homeNameBtn, t.x, t.y)) {
      homeName = getTextInput("Enter Home Team");
    }

    // Scoring buttons
    if (pressed(tdBtn, t.x, t.y))       addScore(tdBtn.value);
    if (pressed(fgBtn, t.x, t.y))       addScore(fgBtn.value);
    if (pressed(safetyBtn, t.x, t.y))   addScore(safetyBtn.value);
    if (pressed(xpBtn, t.x, t.y))       addScore(xpBtn.value);
    if (pressed(twoPtBtn, t.x, t.y))    addScore(twoPtBtn.value);
    if (pressed(minusBtn, t.x, t.y))    addScore(minusBtn.value);

    // Controls
    if (pressed(swapBtn, t.x, t.y)) {
      activeTeam = !activeTeam;
    }
    if (pressed(resetBtn, t.x, t.y)) {
      awayScore = 0;
      homeScore = 0;
      quarter = 1;
      activeTeam = 0;
      awayName = "Away";
      homeName = "Home";
    }
    if (pressed(prevQtrBtn, t.x, t.y)) {
      if (quarter > 1) quarter--;
    }
    if (pressed(nextQtrBtn, t.x, t.y)) {
      if (quarter < 5) quarter++;
    }

    drawScoreboard();
    delay(200); // debounce
  }
}

void addScore(int points) {
  if (activeTeam == 0) {
    awayScore += points;
    if (awayScore < 0) awayScore = 0;
  } else {
    homeScore += points;
    if (homeScore < 0) homeScore = 0;
  }
}

String getTextInput(String prompt) {
  String result = "";
  bool done = false;

  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(20, 20);
  M5.Lcd.print(prompt);
  M5.Lcd.setCursor(20, 60);
  M5.Lcd.print("Use serial input!");

  Serial.println(prompt);
  while (!done) {
    if (Serial.available()) {
      result = Serial.readStringUntil('\n');
      result.trim();
      done = true;
    }
  }
  return result;
}
