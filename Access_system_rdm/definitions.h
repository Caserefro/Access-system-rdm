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
bool def_scr_trig;
bool Access_granted_scr_trig;
bool Access_denied_scr_trig;
bool def_scr_state;
bool WifiAvailable;
bool WifiAvailable_scr;
bool button_trig = false;
bool rdm_isr_trigger = false;
bool FB_sync;
bool perfectMatch;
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
char OfflineDB_Updater_buffer[DATA_TAG_SIZE];
int buffer_index = 0;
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

//Wifi/time related
#include <time.h>
#include <WiFi.h>
#define PLACENAME "x103"
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = -25200;
const int daylightOffset_sec = 3600;
char WebTimeHour[3];
char WebTimeMinute[3];
char WebTimeSecond[3];
char WebDayofMonth[15];
char WebYear[5];
char WebWeekday[10];
int LocalMilis;
int TimeVerifier;
String Localtime = "";
String Weekdaystr, DayofMonthstr, Yearstr;

//interruptions and miscellaneus

#define BUTTON_PIN1 17
#define BUTTON_PIN2 23
#define BUZZER_PIN 19

bool button_trig1 = 0, button_trig2 = 0;

unsigned long button_time1 = 0, button_time2 = 0;
unsigned long last_button_time1 = 0, last_button_time2 = 0;

int ExistentIDs;  // instance of existentids present fix
unsigned long isr_time = 0;
unsigned long last_isr_time = 0;



#endif