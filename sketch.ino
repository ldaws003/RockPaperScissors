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

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(D7)); // random seed of unused pin

  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  pinMode(BTN_3, INPUT_PULLUP);

  display.begin();
  display.clearDisplay();
  display.setContrast(55);
  display.display();
}

int pickRockPaperScissors(){
  return random(1, 4);
}

int verdict(int you, int computer){
  if (you == computer) return 2;               // Draw
  if ((you - computer + 3) % 3 == 1) return 0; // You win
  return 1;                                    // Computer wins
}

void loop() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Choose Rock Paper or Scissors");
  display.display();
  int youpick = 0;

  while(youpick == 0)
  {
    if(digitalRead(BTN_1) == LOW){
      youpick = 1; // picked rock
    }
    else if(digitalRead(BTN_2) == LOW){
      youpick = 2; // picked paper
    }
    else if(digitalRead(BTN_3) == LOW){
      youpick = 3; // picked scissors
    }
  }

  // after a button is pressed
  display.clearDisplay();
  display.setCursor(0, 0);
  switch(youpick){
    case 1:
      display.println("You picked Rock");
      break;
    case 2:
      display.println("You picked Paper");
      break;
    case 3:
      display.println("You picked Scissors");
      break;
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

  display.clearDisplay();
  display.setCursor(0, 0);
  switch(verdict(youpick, mychoice)){
    case 0:
     display.println("You win!!!");
     break;
    case 1:
     display.println("You lose...");
     break;
    case 2:
     display.println("Draw!");
     break;
  }
  display.display();
  delay(1500);
}