//OLED library
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

//RTC library
#include "RTClib.h"
RTC_DS3231 rtc; //Create the RTC object

//Soundboard library
#include "Adafruit_Soundboard.h"
#define SFX_RST 5 //Reset pin, use sfx.reset() command
//Initiate UART communication, no reset pin (-1)
Adafruit_Soundboard sfx(&Serial1, NULL, SFX_RST);

//OLED I2C address
#define OLED_ADDRESS 0x3c
//128 width and 64 height of screen, -1 means no reset wire on the module
Adafruit_SH1106G display(128, 64, &Wire, -1);

//Timer function block library
#include <AutomationTimers.h>

//Timers here
OnDelay holdForSettings(1500);

//SFX board
bool act = 0; //Activity pin on SFX board, low when playing
bool ring = 0; //Start ringing
uint track = 0; //Track selector (0-3)
uint volume = 0; //Volume of SFX board. 0-204 in 2-step increments
bool volUp = 0;
bool volDown = 0;

//Buttons
bool upbutton = 0;
bool downbutton = 0;
bool enterbutton = 0;
bool exitbutton = 0;
bool testbutton = 0;

//Time adjustment
bool setTime = 0;     //Updates set time values to RTC
uint setYear = 2027;  //YYYY
uint setMonth = 1;    //MM
uint setDay = 1;      //DD
uint setHour = 0;     //HH
uint setMinute = 0;   //MM
uint setSecond = 0;   //SS

//menu management
uint menu = 0;
uint selector1 = 1;
bool pastup = 0;
bool pastdown = 0;

//--------------------------------------------------//

//Runs once on startup
void setup() {
  Serial.begin(9600); //start USB <-> PC serial port
  Serial1.begin(9600); //start UART communication to SFX board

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
  pinMode(6, INPUT_PULLUP);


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

  //Update all timer function blocks
  AutomationTimers.update();

  //Hardware input here
  upbutton    = !digitalRead(0);
  downbutton  = !digitalRead(1);
  enterbutton = !digitalRead(2);
  exitbutton  = !digitalRead(3);
  testbutton  = !digitalRead(4);
  act         = !digitalRead(6);
 
  //Main program here


  //Adjust volume
  if (act == 0 && volUp == 1 || volDown == 1) {
    if (volUp == 1) {
      for (uint a = 0; a < 6; a++) {
        volume = sfx.volUp();
      }
    }
    if (volDown ==1) {
      for (uint a = 0; a < 6; a++) {
        volume = sfx.volDown();
      }
    }
    Serial.print("Volume: ");
    Serial.print(volume);
    Serial.println();
  }

  //Play SFX
  if (ring == 1 && act == 0) {
    sfx.playTrack(track);
  }
  if (act == 1) {
    Serial.println("Playing audio!");
  }

  //Time adjustment
  setYear = constrain(setYear, 2000, 2099);
  setMonth = constrain(setMonth, 1, 12);
  setDay = constrain(setDay, 1, 31);
  setHour = constrain(setHour, 0, 23);
  setMinute = constrain(setMinute, 0, 59);
  setSecond = constrain(setSecond, 0, 59);
  if (setTime == 1){
    rtc.adjust(DateTime(setYear, setMonth, setDay, setHour, setMinute, setSecond)); //YYYY, MM, DD, HH, MM, SS
    Serial.println("new time set!");
  }
  

  //Homepage
  //refresh/clear screen
  display.clearDisplay();

  DateTime nowtime = rtc.now(); //updates "nowtime" variable to current time from RTC
  display.setCursor(0,0);
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.println(nowtime.toString(fullBuffer));

  //Enter setting page
  holdForSettings.update(enterbutton);
  if (holdForSettings == 1) {
    menu = 1;
  }
  if (exitbutton == 1) {
    menu = 0;
  }


  //Send output here
  switch (menu) {
    case 0: { //Homepage
       display.clearDisplay();

       DateTime nowtime = rtc.now(); //updates "nowtime" variable to current time from RTC
       display.setCursor(0,0);
       display.setTextSize(2);
       display.setTextColor(SH110X_WHITE);
       display.println(nowtime.toString(fullBuffer));
      break;
    }
    case 1: { //Settings page
      display.clearDisplay();
      display.setCursor(0,0);
      display.setTextSize(2);
      display.setTextColor(SH110X_WHITE);
      display.println("SETTINGS:");

      //Submenus
      if (selector1 == 1) {
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.println("Set Time");
        display.setTextColor(SH110X_WHITE);
      }
        else { display.println("Set Time"); }
      if (selector1 == 2) {
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.println("Alarms");
        display.setTextColor(SH110X_WHITE);
      }
        else { display.println("Alarms"); }
      if (selector1 == 3) {
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.println("Bell Sound");
        display.setTextColor(SH110X_WHITE);
      }
        else { display.println("Bell Sound"); }

      //Move the selector in menu
      if (upbutton == 1 && pastup == 0) {
        --selector1;
      }
      pastup = upbutton;
      if (downbutton == 1 && pastdown == 0) {
        ++selector1;
      }
      pastdown = downbutton;
      selector1 = constrain(selector1, 1, 3);
      Serial.println(selector1);

      break;
    }
  }

  display.display();

}
