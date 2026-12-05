#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>

// Pin mapping matching diagram.json
#define LCD_CLK  D8   // GPIO7 (SCK)
#define LCD_DIN  D0   // GPIO9 (MOSI)
#define LCD_DC   D1   // GPIO3
#define LCD_CS   D2   // GPIO2 (CE)
#define LCD_RST  D3   // GPIO1

// Pin Mapping for buttons
#define BTN_1 D10
#define BTN_2 D5
#define BTN_3 D4

// Software SPI constructor works reliably across all ESP32-S3 pins
Adafruit_PCD8544 display = Adafruit_PCD8544(LCD_CLK, LCD_DIN, LCD_DC, LCD_CS, LCD_RST);

static byte rock_glyph[] = {0x30, 0x48, 0x6c, 0x44, 0x78};
static byte paper_glyph[] = {0x30, 0x28, 0x24, 0x14, 0x0c};
static byte scissor_glyph[] = {0x28, 0x10, 0x28, 0x54, 0x6c};

void setup() {
  Serial.begin(115200);

  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  pinMode(BTN_3, INPUT_PULLUP);

  display.begin();
  display.setContrast(55);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(BLACK);
  display.drawBitmap(10, 10, rock_glyph, 8, 8, BLACK);
  display.display();
}

void loop() {
  if (digitalRead(BTN_1) == LOW) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("You pressed button 1");
    display.display();
    delay(200);
  }
  else if (digitalRead(BTN_2) == LOW) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("You pressed button 2");
    display.display();
    delay(200);
  }
  else if (digitalRead(BTN_3) == LOW) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("You pressed button 3");
    display.display();
    delay(200);
  }
}
