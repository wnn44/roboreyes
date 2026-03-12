#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <FluxGarage_RoboEyes.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
RoboEyes<Adafruit_SSD1306> eyes(display);

void setup() {
  Serial.begin(9600);
  Wire.begin(); // Mega: SDA=20, SCL=21
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED не найден!");
    while (1);
  }
  
  eyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 30);
  
  // Цвета: фон и основной (зрачки)
  eyes.setDisplayColors(BLACK, WHITE); // фон чёрный, глаза белые (инвертировано по сравнению с SSD1306 обычным)
  // Размеры глаз
  eyes.setWidth(36, 36);
  eyes.setHeight(36, 36);
  eyes.setBorderradius(8, 8);
  eyes.setSpacebetween(10);
  
  // Автоматические анимации
  eyes.setAutoblinker(ON, 3, 2);
  eyes.setIdleMode(ON, 2, 2);
  
  eyes.setMood(DEFAULT);
  
  delay(500);
}

void loop() {
  eyes.update();
  
  static unsigned long lastChange = 0;
  if (millis() - lastChange > 10000) {
    lastChange = millis();
    static int mood = 0;
    switch (mood) {
      case 0: eyes.setMood(DEFAULT); break;
      case 1: eyes.setMood(HAPPY); break;
      case 2: eyes.setMood(TIRED); break;
      case 3: eyes.setMood(ANGRY); break;
    }
    mood = (mood + 1) % 4;
  }
}
