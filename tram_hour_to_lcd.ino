#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2); // RS, EN, 4,5,6,7 
String incoming = "";
String displayLine[2];
int scrollIndex[2] = {0, 0};
bool scrolling[2] = {false, false};
unsigned long lastScroll = 0;
const int scrollDelay = 400;     
const int pauseDelay = 1500;      

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.print("Tram Display");
  delay(1000);
  lcd.clear();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      int sep = incoming.indexOf('|');
      if (sep != -1) {
        displayLine[0] = incoming.substring(0, sep);
        displayLine[1] = incoming.substring(sep + 1);
      } else {
        displayLine[0] = incoming;
        displayLine[1] = "";
      }
      scrollIndex[0] = 0;
      scrollIndex[1] = 0;
      scrolling[0] = displayLine[0].length() > 16;
      scrolling[1] = displayLine[1].length() > 16;
      incoming = "";
      lcd.clear();
      lastScroll = millis(); 
    } else if (c != '\r') {
      incoming += c;
    }
  }

  unsigned long now = millis();
  for (int row = 0; row < 2; row++) {
    if (scrolling[row] && now - lastScroll >= scrollDelay) {
      lastScroll = now;
      String line = displayLine[row];
      int len = line.length();

      // -- Print
      lcd.setCursor(0, row);
      lcd.print(line.substring(scrollIndex[row], scrollIndex[row] + 16));

      // -- Handle Scroll
      if (scrollIndex[row] == 0 || scrollIndex[row] >= len - 16) {
        delay(pauseDelay);
      }

      scrollIndex[row]++;
      if (scrollIndex[row] > len - 16) scrollIndex[row] = 0;
    } else if (!scrolling[row]) {
      // -- Padding
      lcd.setCursor(0, row);
      lcd.print(displayLine[row] + String(' ', 16 - displayLine[row].length()));
    }
  }
}
