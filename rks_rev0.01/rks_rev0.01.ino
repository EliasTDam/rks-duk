//OLED library
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

//RTC library
#include "RTClib.h"
RTC_DS3231 rtc; //Create the RTC object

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

//Time adjustment
bool setTime = 0;     //Updates set time values to RTC
uint setYear = 2027;     //YYYY
uint setMonth = 1;    //MM
uint setDay = 1;      //DD
uint setHour = 0;     //HH
uint setMinute = 0;   //MM
uint setSecond = 0;   //SS

//--------------------------------------------------//

//Runs once on startup
void setup() {
  Serial.begin(9600); //start USB <-> PC serial port

  //Start RTC module communication
  if (!rtc.begin()) {
    Serial.println("RTC module not found");
    while (1) {
     Serial.println("RTC module connected"); 
    }
  }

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
  display.println("system booting...");

  display.display(); //Transfer buffer to OLED
  delay(2500); //Wait
  display.clearDisplay(); //Clear OLED
  display.display(); //Transfer buffer to OLED
}

//------------------------------------------------------//

//Runs over and over again
void loop() {

//Time formats
char fullBuffer[] = "DD.MM.YYYY hh:mm:ss";
char dateBuffer[] = "DD.MM:YYYY";
char timeBuffer[] = "hh:mm:ss";
char weekdayBuffer[] = "DDD";

  //Hardware input here
  upbutton = !digitalRead(0);
  downbutton = !digitalRead(1);
  enterbutton = !digitalRead(2);
  exitbutton = !digitalRead(3);
  testbutton = !digitalRead(4);
 
  //Main program here

  //Time adjustment
  setYear = constrain(setYear, 2000, 2099);
  setMonth = constrain(setMonth, 1, 12);
  setDay = constrain(setDay, 1, 31);
  setHour = constrain(setHour, 0, 23);
  setMinute = constrain(setMinute, 0, 59);
  setSecond = constrain(setSecond, 0, 59);
  if(setTime == 1){
    rtc.adjust(DateTime(setYear, setMonth, setDay, setHour, setMinute, setSecond)); //YYYY, MM, DD, HH, MM, SS
    Serial.println("new time set!");
  }
  

  //refresh/clear screen
  display.clearDisplay();

  DateTime nowtime = rtc.now(); //updates "nowtime" variable to current time from RTC
  display.setCursor(0,0);
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.println(nowtime.toString(fullBuffer));
  //Send output here
  display.display();
  delay(10);

}
