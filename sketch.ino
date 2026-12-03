#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>

// Pin mapping matching diagram.json
#define LCD_CLK  D8   // GPIO7 (SCK)
#define LCD_DIN  D0   // GPIO9 (MOSI)
#define LCD_DC   D1   // GPIO3
#define LCD_CS   D2   // GPIO2 (CE)
#define LCD_RST  D3   // GPIO1

// Software SPI constructor works reliably across all ESP32-S3 pins
Adafruit_PCD8544 display = Adafruit_PCD8544(LCD_CLK, LCD_DIN, LCD_DC, LCD_CS, LCD_RST);

static byte rock_glyph[] = {0x30, 0x48, 0x6c, 0x44, 0x78};
static byte paper_glyph[] = {0x30, 0x28, 0x24, 0x14, 0x0c};
static byte scissor_glyph[] = {0x28, 0x10, 0x28, 0x54, 0x6c};


void setup() {
  Serial.begin(115200);

  Serial.println("");
  Serial.println("Hello, XIAO ESP32-S3!");
  Serial.println("Welcome to Wokwi :-)");

  display.begin();
  display.setContrast(55); // Adjust between 40-65 if text looks faint or too dark
  display.clearDisplay();

  display.drawBitmap(10, 10, rock_glyph, 8, 8, BLACK);

  // display.setTextSize(1);
  // display.setTextColor(BLACK);
  // display.setCursor(0, 0);
  // display.println("XIAO ESP32-S3");
  // display.println("Nokia 5110");
  // display.println("Wokwi Test!");
  display.display();
}

void loop() {

}
