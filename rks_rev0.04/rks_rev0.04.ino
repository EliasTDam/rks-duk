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
#define SFX_RST -1 //Reset pin, use sfx.reset() command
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
OnDelay holdForTest(1500);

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
bool setTime = 0;     //Updates set time values to RTC. WARNING: do not hold on, bus overflow.
uint setYear = 2027;  //YYYY
uint setMonth = 1;    //MM
uint setDay = 1;      //DD
uint setHour = 0;     //HH
uint setMinute = 0;   //MM
uint setSecond = 0;   //SS

//menu management
uint menu = 0;
uint selector1 = 1;
uint selector2 = 1;
uint selector3 = 1;
bool pastup = 0;
bool pastup2 = 0;
bool pastdown = 0;
bool pastdown2 = 0;
bool pastenter = 0;
bool pastexit = 0;

bool pasttest = 0;
bool pastact = 0;

bool RTCconnected = 0;
bool OLEDconnected = 0;
bool SFXconnected = 0;
bool moduleERROR = 0;
//--------------------------------------------------//

//Runs once on startup
void setup() {
  delay(1000); //Let things power up before continuing

    //Digital inputs for buttons. 0 when connected to GND (NC)
  pinMode(0, INPUT_PULLUP);
  pinMode(1, INPUT_PULLUP);
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);
  pinMode(6, INPUT_PULLUP);

  Wire.begin(); //Start I2C bus
  Serial.begin(9600); //Start USB <-> PC serial port
  delay(1000); //Wait for PC connection

  //Start and check RTC module communication
  for (uint a = 0; a <3; a++) {
    if (rtc.begin()) {
      RTCconnected = 1;
      break;
    }
    else {
      Serial.println("RTC module not found");
      delay(100);
    }
  }
  if (RTCconnected) {
    Serial.println("RTC connected");
    }
    else {
     Serial.println("RTC initialization failed (3 attempts)"); 
    }


  //Start and check OLED module communication
  for (uint a = 0; a <3; a++) {
    if (display.begin(OLED_ADDRESS, true)) {
      OLEDconnected = 1;
      break;
    }
    else {
      Serial.println("OLED module not found");
      delay(100);
    }
  }
  if (OLEDconnected) {
    Serial.println("OLED connected");
    }
    else {
     Serial.println("OLED initialization failed (3 attempts)"); 
    }


  //start and check SFX module communication
  Serial1.begin(9600); //Start UART communication to SFX board
  if (!sfx.listFiles()) {
    Serial.println("SFX module not found or no files found");
  }
  else { 
    SFXconnected = 1;
    Serial.println("SFX module connected");
  }


  display.clearDisplay(); //Clear OLED
  display.display(); //Transfer buffer to OLED

  //Boot text
  display.setCursor(0,0);
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.println("System starting...");
  if (RTCconnected == 0 || OLEDconnected == 0 || SFXconnected == 0) {
    moduleERROR = 1;
    display.setCursor (0, 30);
    display.println("Module communication error, try powercycle");
    display.display();
    delay(2500);
  }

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
  if (act == 0 && (volUp == 1 || volDown == 1)) {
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
  
  holdForTest.update(testbutton);
  if (holdForTest == 1 && pasttest == 0) {
    ring = 1;
  }
  pasttest = holdForTest;
  //Play SFX
  if (ring == 1 && act == 0) {
    ring = 0; //Clear ring request

    if (sfx.playTrack(track)) {
      Serial.println("Playback request accepted");
    }
    else {
      Serial.println("Playback request FAILED");
    }
  }
  if (act == 1 && pastact == 0) {
    Serial.println("Playing audio!");
  }
  pastact = act;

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
    setTime = 0; //Reset time setting
  }
  
  //Enter setting page
  holdForSettings.update(enterbutton);
  if (holdForSettings == 1) {
    menu = 1;
  }

  //Exit button functions
  if (exitbutton == 1 && pastexit == 0 && menu == 1) {
    menu = 0;
    selector1 = 1;
  }
    else if (exitbutton == 1 && pastexit == 0 && (menu == 2 || menu == 3 || menu == 4)) {
      menu = 1;
    }
  pastexit = exitbutton;



  //Send output here
  switch (menu) {
    case 0: { //Homepage
       display.clearDisplay();

       DateTime nowtime = rtc.now(); //updates "nowtime" variable to current time from RTC
       display.setCursor(0,0);
       display.setTextSize(2);
       display.setTextColor(SH110X_WHITE);
       display.println(nowtime.toString(fullBuffer));
       display.println(nowtime.toString(weekdayBuffer));
       if (moduleERROR == 1) {
        display.setTextSize(1);
        display.println("MODULE ERROR!!!");
        display.println("PLEASE POWERCYCLE");
       }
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
      

      if (selector1 == 1 && enterbutton == 1 && pastenter == 0) {
        menu = 2; //set time menu
      }
        else if (selector1 == 2 && enterbutton == 1 && pastenter == 0) {
          menu = 3; //Alarms menu
        }
        else if (selector1 == 3 && enterbutton == 1 && pastenter == 0) {
          menu = 4; //Bell sound menu
        }
      pastenter = enterbutton;

      break;

    case 2: { //Set time page
      display.clearDisplay();
      display.setCursor(0,0);
      display.setTextSize(2);
      display.setTextColor(SH110X_WHITE);
      display.println("SET TIME:");
      if (selector2 == 1) {
        display.println("YEAR");
        display.println(setYear);
        if (upbutton == 1 && pastup2 == 0) {
          ++setYear;
        }
        pastup2 = upbutton;
        if (downbutton == 1 && pastdown2 == 0) {
          --setYear;
        }
        pastdown2 = downbutton;
      }
      else if (selector2 == 2) {
        display.println("MONTH");
        display.println(setMonth);
        if (upbutton == 1 && pastup2 == 0) {
          ++setMonth;
        }
        pastup2 = upbutton;
        if (downbutton == 1 && pastdown2 == 0) {
          --setMonth;
        }
        pastdown2 = downbutton;
      }
      else if (selector2 == 3) {
        display.println("DAY");
        display.println(setDay);
        if (upbutton == 1 && pastup2 == 0) {
          ++setDay;
        }
        pastup2 = upbutton;
        if (downbutton == 1 && pastdown2 == 0) {
          --setDay;
        }
        pastdown2 = downbutton;
      }
      else if (selector2 == 4) {
        display.println("HOUR");
        display.println(setHour);
        if (upbutton == 1 && pastup2 == 0) {
          ++setHour;
        }
        pastup2 = upbutton;
        if (downbutton == 1 && pastdown2 == 0) {
          --setHour;
        }
        pastdown2 = downbutton;
      }
      else if (selector2 == 5) {
        display.println("MINUTE");
        display.println(setMinute);
        if (upbutton == 1 && pastup2 == 0) {
          ++setMinute;
        }
        pastup2 = upbutton;
        if (downbutton == 1 && pastdown2 == 0) {
          --setMinute;
        }
        pastdown2 = downbutton;
      }
      else if (selector2 == 6) {
        display.println("SECOND");
        display.println(setSecond);
        if (upbutton == 1 && pastup2 == 0) {
          ++setSecond;
        }
        pastup2 = upbutton;
        if (downbutton == 1 && pastdown2 == 0) {
          --setSecond;
        }
        pastdown2 = downbutton;
      }
      else if (selector2 == 7) {
        setTime = 1;
        selector2 = 1;
        menu = 1;
      }

    //Enter to next value
    if (enterbutton == 1 && pastenter == 0) {
      ++selector2;
    }
    pastenter = enterbutton;
      }
    }
      break;
    
    case 3: { //Alarms page
      display.clearDisplay();
      display.setCursor(0,0);
      display.setTextSize(2);
      display.setTextColor(SH110X_WHITE);
      display.println("ALARMS:");
    }
      break;
    
    case 4: { //Bell sound page
      display.clearDisplay();
      display.setCursor(0,0);
      display.setTextSize(2);
      display.setTextColor(SH110X_WHITE);
      display.println("Bell Sound:");
      //Submenus
      display.setTextSize(1);
      if (selector3 == 1) {
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.println("Classic");
        display.setTextColor(SH110X_WHITE);
      }
        else { display.println("Classic"); }
      if (selector3 == 2) {
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.println("Old Bell");
        display.setTextColor(SH110X_WHITE);
      }
        else { display.println("Old Bell"); }
      if (selector3 == 3) {
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.println("Train Station");
        display.setTextColor(SH110X_WHITE);
      }
        else { display.println("Train Station"); }
      if (selector3 == 4) {
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.println("Loud siren");
        display.setTextColor(SH110X_WHITE);
      }
        else { display.println("Loud siren"); }

      //Move the sound selector 
      if (upbutton == 1 && pastup == 0) {
        --selector3;
      }
      pastup = upbutton;
      if (downbutton == 1 && pastdown == 0) {
        ++selector3;
      }
      pastdown = downbutton;
      selector3 = constrain(selector3, 1, 4);

      //Track selected on enterpress
      if (selector3 == 1 && enterbutton == 1 && pastenter == 0) {
        track = 0; //Classic
        menu = 1; //setting menu
      }
        else if (selector3 == 2 && enterbutton == 1 && pastenter == 0) {
          track = 1; //Old Bell
          menu = 1; //setting menu
        }
        else if (selector3 == 3 && enterbutton == 1 && pastenter == 0) {
          track = 2; //Train Station
          menu = 1; //setting menu
        }
        else if (selector3 == 4 && enterbutton == 1 && pastenter == 0) {
          track = 3; //Loud Siren
          menu = 1; //setting menu
        }
      pastenter = enterbutton;
      }
    
      break;
    }
  

  //Update the display
  static unsigned long lastRefresh = 0;
  if (millis() - lastRefresh >= 20) {
   display.display();
   lastRefresh = millis();
  }
  }
