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
#define BTN_1 D10 // Rock
#define BTN_2 D5  // Paper
#define BTN_3 D4  // Scissors

// Software SPI constructor works reliably across all ESP32-S3 pins
Adafruit_PCD8544 display = Adafruit_PCD8544(LCD_CLK, LCD_DIN, LCD_DC, LCD_CS, LCD_RST);

short RandomNumber;
int lastValue1 = digitalRead(BTN_1);
int lastValue2 = digitalRead(BTN_2);
int lastValue3 = digitalRead(BTN_3);

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(D7)); // random seed of unused pin

  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  pinMode(BTN_3, INPUT_PULLUP);

  lastValue1 = digitalRead(BTN_1);
  lastValue2 = digitalRead(BTN_2);
  lastValue3 = digitalRead(BTN_3);

  display.begin();
  display.setContrast(55);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(BLACK);
  display.drawBitmap(42, 24, rock_glyph, 8, 8, BLACK);
  display.display();
}

void loop() {
  game();
}

int pickRockPaperScissors(){
  return random(1, 4);
}

int verdict(int you, int computer){
  if (you == computer) return 2;               // Draw
  if ((you - computer + 3) % 3 == 1) return 0; // You win
  return 1;                                    // Computer wins
}


void game(){
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Choose Rock Paper or Scissors");
  display.display();
  while(
    (digitalRead(BTN_1) == lastValue1) && 
    (digitalRead(BTN_2) == lastValue2) && 
    (digitalRead(BTN_3) == lastValue3)
    )
  {
    // do nothing
    lastValue1 = digitalRead(BTN_1);
    lastValue2 = digitalRead(BTN_2);
    lastValue3 = digitalRead(BTN_3);
  }

  int youpick = 0;

  // after a button is pressed
  display.clearDisplay();
  display.setCursor(0, 0);
  if (digitalRead(BTN_1) == LOW) {
    youpick = 1;
    display.println("You picked Rock");
  }
  else if (digitalRead(BTN_2) == LOW) {
    youpick = 2;
    display.println("You picked Paper");
  }
  else if (digitalRead(BTN_3) == LOW) {
    youpick = 3;
    display.println("You picked Scissors");
  }
  display.display();
  delay(1000);

  int mychoice = pickRockPaperScissors();
  display.clearDisplay();
  display.setCursor(0, 0);
  switch(mychoice){
    case 1:
      display.println("I picked rock");
      break;
    case 2:
      display.println("I picked Paper");
      break;
    case 3:
      display.println("I picked Scissors");
      break;
  }
  display.display();
  delay(1000);

  switch(verdict(youpick, mychoice)){
    case 0:
     display.clearDisplay();
     display.setCursor(0, 0);
     display.println("You win!!!");
     display.display();
     break;
    case 1:
     display.clearDisplay();
     display.setCursor(0, 0);
     display.println("You lose...");
     display.display();
     break;
    case 2:
     display.clearDisplay();
     display.setCursor(0, 0);
     display.println("Draw!");
     display.display();
     break;
  }
  delay(1500);

  // resetting buttons
  lastValue1 = HIGH;
  lastValue2 = HIGH;
  lastValue3 = HIGH;

}