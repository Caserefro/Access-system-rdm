#ifndef definitions.h
#define definitions_h
/*
  ACCESS SYSTEM, TECNM ITV CPA 2023.\

Structure explanation:
A general ino file that describes the flow of the program, that also indicates the build
a bitmap.h file for all screen output, a headers.h for all the functions, 
and a general definitions.h file for global variables and library includes
  
*/

// system FLAGS
bool rdm_isr_trigger = 0;
bool perfectMatch = 0;
int makeRecord = 0;
bool AddMode = 0;
bool DelMode = 0;
int TimeRemaining = 0;
bool Firebase_Buffer_Obtained = 0;
bool UpdateResult = 0;
bool parsed = 0;
int ButtonActiveTime = 0;
int Button3TimesPressed  = 0;
// rdm
#include <SoftwareSerial.h>
#include <arduino.h>
#define RX_PIN 4
#define TX_PIN 34  // Pin not used, check documentation.
#define ISR_PINJ2 2
#define BUFFER_SIZE 11
#define DATA_TAG_SIZE 8
const int BEGIN_DATA = 51;  // ASCII 3
const int END_DATA = 32;    // ASCII space

// rdm variables
SoftwareSerial ssrfid(RX_PIN, TX_PIN);
char reading_buffer[BUFFER_SIZE];
char OfflineDB_Updater_buffer[DATA_TAG_SIZE + 1];
bool call_extract_tag = false;

// OLED
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SPI.h>
#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// SD Card reader
#include <FS.h>
#include <SPIFFS.h>
#define FORMAT_SPIFFS_IF_FAILED true

//Wifi/time/Firebase related
#include <time.h>
#include <WiFiManager.h>
#include <FirebaseESP32.h>

#define PLACENAME "x103"

//Provide the token generation process info.
#include "addons/TokenHelper.h"
//Provide the RTDB payload printing info and other helper functions.
#include "addons/RTDBHelper.h"

//Define Firebase Data object
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// Variable to save USER UID
String uid;

// Variables to save database paths
String databasePath = "";
String IDPath;
String RecordsPath;
FirebaseJson IDs_json;
FirebaseJson Records_Json;
WiFiManager wm;

const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = -25200;
const int daylightOffset_sec = 3600;
struct tm timeinfo;
char WebTimeHour[3];
char WebTimeMinute[3];
char WebTimeSecond[3];
int TimeatNTPsync = 0, LocalHour = 0, LocalMinute = 0;

String MDYDate;           //used for saving the date in MDY readable format 	Thu, Aug 23 2023
String DateBuffer;        // Used the actual text message in Records "On " + MDYDate + "at " + String(WebTimeHour) ....
String TodaysDateBuffer;  // Used in Records Usual format 08/23/01
String HourBuffer;        // Used for general Text Handling

//interruptions and miscellaneus
TaskHandle_t Task2;

#define BUTTON1_PIN 32
#define BUTTON2_PIN 23
#define BUTTON3_PIN 25

volatile bool Button1_Flag = 0, Button2_Flag = 0, Button3_Flag = 0;
bool OneMinTimerFlag = 0;
int OneDaytimerFlag = 1440;  //amount of minutes in a day
int timeout = 120;
volatile unsigned long Button1_Time = 0, Button2_Time = 0, Button3_Time = 0;
volatile unsigned long Last_Button1_Time = 0, Last_Button2_Time = 0, Last_Button3_Time = 0;
hw_timer_t* timer = NULL;

int ExistentIDs;
unsigned long isr_time = 0;
unsigned long last_isr_time = 0;



#endif