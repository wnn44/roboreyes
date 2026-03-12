/* * Анимированные глаза (RoboEyes) на OLED SSD1306 * Платформа: Arduino Mega 2560 (I2C: SDA = 20, SCL = 21) */
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <FluxGarage_RoboEyes.h>

// ========================================== // КОНФИГУРАЦИЯ ДИСПЛЕЯ // ==========================================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_I2C_ADDR 0x3C // Стандартный I2C адрес для большинства 0.96" OLED

// ========================================== // КОНФИГУРАЦИЯ ГЛАЗ (ВНЕШНИЙ ВИД И АНИМАЦИЯ) // ==========================================
#define EYE_WIDTH 36 // Ширина одного глаза
#define EYE_HEIGHT 36 // Высота одного глаза
#define EYE_RADIUS 8 // Радиус скругления углов
#define EYE_SPACING 10 // Расстояние между глазами
#define FPS 30 // Частота кадров анимации (Frames Per Second)

// ========================================== // НАСТРОЙКИ ЛОГИКИ // ==========================================
#define MOOD_CHANGE_INTERVAL 10000 // Интервал смены эмоций (в миллисекундах)
#define SERIAL_BAUD_RATE 115200 // Скорость Serial порта (115200 быстрее и современнее 9600)

// Инициализация объектов дисплея и глаз
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
RoboEyes<Adafruit_SSD1306> eyes(display);

// Массив доступных эмоций для удобного переключения в цикле
const int availableMoods[] = {DEFAULT, HAPPY, TIRED, ANGRY};
const uint8_t numMoods = sizeof(availableMoods) / sizeof(availableMoods[0]);

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  // Инициализация шины I2C. На Arduino Mega аппаратно используются пины: SDA=20, SCL=21
  Wire.begin();
  
  // Попытка инициализации дисплея
  // Макрос F() переносит строку во Flash-память, экономя оперативную (RAM)
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    Serial.println(F("КРИТИЧЕСКАЯ ОШИБКА: OLED SSD1306 не найден!"));
    while (true) {
      // Бесконечный цикл остановки программы при ошибке дисплея
      delay(10);
    }
  }
  Serial.println(F("OLED успешно инициализирован. Запуск RoboEyes..."));
  
  // Базовая настройка глаз
  eyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, FPS);
  
  // Настройка цветов: фон чёрный, зрачки белые (специфика отрисовки RoboEyes)
  eyes.setDisplayColors(BLACK, WHITE);
  
  // Применение размеров и отступов из блока конфигурации
  eyes.setWidth(EYE_WIDTH, EYE_WIDTH);
  eyes.setHeight(EYE_HEIGHT, EYE_HEIGHT);
  eyes.setBorderradius(EYE_RADIUS, EYE_RADIUS);
  eyes.setSpacebetween(EYE_SPACING);
  
  // Настройка автоматических анимаций (моргание и блуждающий взгляд)
  // ON - включено, 3 - макс. время между морганиями (сек), 2 - мин. время
  eyes.setAutoblinker(ON, 3, 2);
  eyes.setIdleMode(ON, 2, 2);
  
  // Устанавливаем начальное настроение
  eyes.setMood(DEFAULT);
  
  // Небольшая пауза перед началом работы цикла
  delay(500);
}

void loop() {
  // Обязательный вызов обновления экрана (должен вызываться максимально часто)
  eyes.update();
  
  // Статические переменные сохраняют свои значения между вызовами loop()
  static unsigned long lastMoodChangeTime = 0;
  static uint8_t currentMoodIndex = 0;
  
  // Неблокирующая проверка времени для смены эмоции
  if (millis() - lastMoodChangeTime >= MOOD_CHANGE_INTERVAL) {
    lastMoodChangeTime = millis(); // Сброс таймера
    
    // Переход к следующей эмоции в массиве по кругу
    currentMoodIndex = (currentMoodIndex + 1) % numMoods;
    eyes.setMood(availableMoods[currentMoodIndex]);
    
    Serial.print(F("Смена эмоции на индекс: "));
    Serial.println(currentMoodIndex);
  }
}
