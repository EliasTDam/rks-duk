//OLED library
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

//OLED I2C address
#define OLED_ADDRESS 0x3c
//128 width and 64 height of screen, -1 means no reset wire on the module
Adafruit_SH1106G display(128, 64, &Wire, -1);

//Buttons
bool upbutton = 0;
bool downbutton = 0;
bool enterbutton = 0;
bool exitbutton = 0;
bool testbutton = 0;

//OLED snake test
uint snakeX = 0;
uint snakeY = 0;

//Runs once on startup
void setup() {
  Serial.begin(9600);

  //Digital inputs for buttons. 0 when connected to GND (NC)
  pinMode(0, INPUT_PULLUP);
  pinMode(1, INPUT_PULLUP);
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);


  //Start OLED display
  delay(500);
  display.begin(OLED_ADDRESS, true);
  display.clearDisplay(); //Clear OLED
  display.display(); //Transfer buffer to OLED
  //Boot text
  display.setCursor(0,0);
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.println("RKS systembooting...");

  display.display(); //Transfer buffer to OLED
  delay(5000); //Wait
  display.clearDisplay(); //Clear OLED
  display.display(); //Transfer buffer to OLED
}

//Runs over and over again
void loop() {

  //Read input here
  upbutton = !digitalRead(0);
  downbutton = !digitalRead(1);
  enterbutton = !digitalRead(2);
  exitbutton = !digitalRead(3);
  testbutton = !digitalRead(4);

  //Main program here
  if (upbutton == 1) {
    ++snakeY;
  }
  if (downbutton ==1) {
    --snakeY;
  }
  if (enterbutton == 1) {
    ++snakeX;
  }
  if (exitbutton ==1) {
    --snakeX;
  }
  snakeY = constrain(snakeY, 0, 63);
  snakeX = constrain(snakeX, 0, 127);
  //Send output here
  display.clearDisplay();
  display.display();
  display.drawCircle(snakeX, snakeY, 2, SH110X_WHITE);
  display.display();

}
