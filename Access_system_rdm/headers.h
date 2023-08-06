#ifndef headers.h
#define headers_h
/*
  ACCESS SYSTEM, TECNM ITV CPA 2023.
*/
#include "C:\Users\caser\Documents\GitHub\Access-system-rdm\Access_system_rdm\definitions.h"
#include "C:\Users\caser\Documents\GitHub\Access-system-rdm\Access_system_rdm\bitmaps.h"
#include "C:\Users\caser\Documents\GitHub\Access-system-rdm\Access_system_rdm\Credentials.h"

//Prototypes----------------------------
void def_scr();                                                                                     //working? redo pending
void Access_granted_scr();                                                                          //working? redo pending
void Access_denied_scr();                                                                           //working? redo pending
void IRAM_ATTR rdmISR();                                                                            //working
void IRAM_ATTR button1isr();                                                                        //working
void IRAM_ATTR button2isr();                                                                        //working
void IsError(int error_code);                                                                       //working?
void IDextracter(int mode);                                                                         //working
int deleteFile(fs::FS& fs, const char* path);                                                       //working
int IDs_in_database();                                                                              //working
int ID_Comparator(int SD_searching_index, byte* Comparedbuffer, byte handshake);                    //working
int SD_BinSearch_EX(int startSDidxval, int endSDidxval, byte* Comparedbuffer, byte handshake);      //working
int SD_BinSearch_APROX(int ExistentIDs, byte* Comparedbuffer, byte handshake, bool& perfectMatch);  //working
int AddorDel_OfflineDB(bool mode);                                                                  //working
int registermaker(int registercode);
void getTime();
String getLocalTime();
/* debug functions 
void listDir(fs::FS& fs, const char* dirname, uint8_t levels)
void readFile(fs::FS& fs, const char* path)
*/
//Prototypes--END----------------------------

void def_scr() {  //default screen, may become an animation, but idk
  if (def_scr_state)
    return;
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Escanee_tarjeta, 124, 15, SSD1306_WHITE);
  display.drawBitmap(20, 19, epd_bitmap_Logosbmp, 88, 41, SSD1306_WHITE);
  display.display();
  def_scr_state = 1;
  rdm_isr_trigger = false;
  ssrfid.flush();
}

void Access_granted_scr() {
  //  tone(BUZZER_PIN, 1200, 175);
  def_scr_state = 0;
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Access_granted, 124, 15, SSD1306_WHITE);
  display.drawBitmap(8, 23, epd_bitmap_Tiempo_restante, 111, 27, SSD1306_WHITE);
  for (int progress = 0; progress < 20; progress++) {
    display.fillRect(10, 36, map(progress, 0, 20, 0, 107), 12, SSD1306_WHITE);
    if (progress < 20) {
      delay(500);
      display.display();
    }
  }
  rdm_isr_trigger = false;
  ssrfid.flush();
}

void Access_denied_scr() {
  //  tone(BUZZER_PIN, 1200, 85);
  //  tone(BUZZER_PIN, 750, 85);
  def_scr_state = 0;
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Access_denied, 124, 15, SSD1306_WHITE);
  display.drawBitmap(20, 19, epd_bitmap_Logosbmp, 88, 41, SSD1306_WHITE);
  display.display();
}

void IRAM_ATTR rdmISR() {  //INTERRUPTION AND ERROR HANDLING---------------------------------------------------------------
  rdm_isr_trigger = true;
}

/*void IRAM_ATTR buttonisr() { prototype for add function. 
  button_time = millis();
  if (button_time - last_button_time > 250) {
    button_trig = !button_trig;
    last_button_time = button_time;
    if (button_trig)
      FB_Add_sync++;
  }
}*/

void IRAM_ATTR button1isr() {
  button_time1 = millis();
  if (button_time1 - last_button_time1 > 250) {
    button_trig1 = true;
    last_button_time1 = button_time1;
  }
}
void IRAM_ATTR button2isr() {
  button_time2 = millis();
  if (button_time2 - last_button_time2 > 250) {
    button_trig2 = true;
    last_button_time2 = button_time2;
  }
}

void IsError(int ResponseCode) {
  if (ResponseCode < 0) {
    Serial.print("An error has occurred. Code:");
    Serial.print(ResponseCode);
    delay(5000);
  }
  if (ResponseCode < -99) {
    for (;;) {
      Serial.print("A fatal error has occured. Code:");
      Serial.print(ResponseCode);
      Serial.print("Reinicie el equipo, y cheque la documentacion para mas informacion.");
      delay(5000);
      //agregar pantalla de error en UI.
    }
  }
}
/*
  Documentation not yet written, therefore here's  a brief explanation of how error codes are supposed***** to work.
  -1 to -100 are reserved for program errors
  -101 to -200 are for Hardware problems
  -400 to -500 are for web/red error
*/

void IDextracter(int mode) {
  buffer_index = 0;
  for (;;) {
    int ssvalue = ssrfid.read();
    if (ssvalue == -1)
      continue;

    reading_buffer[buffer_index++] = ssvalue;

    if (ssvalue == END_DATA) {
      rdm_isr_trigger = false;
      buffer_index = 0;
      if (mode == 1) {
        for (int i = 2; i < 10; i++)
          reading_buffer[i - 2] = OfflineDB_Updater_buffer[i];
      }
      return;
    }
  }
}

/*--------------------------------------------------------- DEBUG
void listDir(fs::FS& fs, const char* dirname, uint8_t levels) {
  Serial.printf("Listing directory: %s\r\n", dirname);

  File root = fs.open(dirname);
  if (!root) {
    Serial.println("- failed to open directory");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println(" - not a directory");
    return;
  }

  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.print("  DIR : ");
      Serial.println(file.name());
      if (levels) {
        listDir(fs, file.path(), levels - 1);
      }
    } else {
      Serial.print("  FILE: ");
      Serial.print(file.name());
      Serial.print("\tSIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}

void readFile(fs::FS& fs, const char* path) {
  Serial.printf("Reading file: %s\r\n", path);

  File file = fs.open(path);
  if (!file || file.isDirectory()) {
    Serial.println("- failed to open file for reading");
    file.close();
    return;
  }

  Serial.println("- read from file:");
  while (file.available()) {
    Serial.write(file.read());
  }
  file.close();
}
//--------------------------------------------------------- DEBUG*/

int deleteFile(fs::FS& fs, const char* path) {
  Serial.printf("Deleting file: %s\r\n", path);
  if (fs.remove(path)) {
    Serial.println("- file deleted");
    return 1;
  } else {
    Serial.println("- delete failed");
    return -1;
  }
}

int IDs_in_database() {  // -1 failed to open file for reading  1 OK
  File IDs_in_database_File = SPIFFS.open("/IDs.txt", FILE_READ);
  if (!IDs_in_database_File || IDs_in_database_File.isDirectory()) {
    Serial.println("- failed to open file for reading IDs_in_database()");
    IsError(-102);
    return -1;
  }
  ExistentIDs = IDs_in_database_File.size() / DATA_TAG_SIZE;
  IDs_in_database_File.close();
  return 1;
}

int ID_Comparator(int SD_searching_index, byte* Comparedbuffer, byte handshake) {  //works ONLY with the readed card, (might fix.) -1 failed to open file for reading
  //all this  opening and closing bs might be slow af. can upgrade timers by not opening and closing files each time you compare. (pending)
  File file = SPIFFS.open("/IDs.txt", FILE_READ);
  if (!file || file.isDirectory()) {
    Serial.println("- failed to open file for reading ID_Comparator ");
    IsError(-102);
    return -1;
  }

  file.seek(SD_searching_index * DATA_TAG_SIZE);
  int coincidencias = 0;
  byte IDSD[DATA_TAG_SIZE];  // ID from the offline DB, doesnt include handshake bytes.
  for (int i = 0; i < DATA_TAG_SIZE; i++, coincidencias++) {
    IDSD[i] = file.read();
    if (IDSD[i] == Comparedbuffer[i + handshake])
      continue;
    if (IDSD[i] > Comparedbuffer[i + handshake]) {
      file.close();
      return 2;  // Card being compared is smaller than the one in SD.
    }
    file.close();
    return 3;  // Card being compared is larger than the one in SD.
  }
  file.close();
  if (coincidencias == 8) {
    return 1;  //Successful match.
  }
  return -2;  //General error.
}

int SD_BinSearch_EX(int startSDidxval, int endSDidxval, byte* Comparedbuffer, byte handshake) {  //used for fast finding.
  if (startSDidxval > endSDidxval) {
    return -1;  //not found
  }
  int middle = (startSDidxval + endSDidxval) / 2;
  if (ID_Comparator(middle, Comparedbuffer, handshake) == 1) {
    return middle;
  }
  if (ID_Comparator(middle, Comparedbuffer, handshake) == 2) {
    return SD_BinSearch_EX(startSDidxval, middle - 1, Comparedbuffer, handshake);
  }
  if (ID_Comparator(middle, Comparedbuffer, handshake) == 3) {
    return SD_BinSearch_EX(middle + 1, endSDidxval, Comparedbuffer, handshake);
  }
  return -1;  //not found
}

// Returns element closest to target in arr[]----------------------------

int SD_BinSearch_APROX(int ExistentIDs, byte* Comparedbuffer, byte handshake, bool& perfectMatch) {  //used for adding and deleting IDs
  perfectMatch = false;

  //left-side case
  int LoLimtest = ID_Comparator(0, Comparedbuffer, handshake);
  if (LoLimtest == 1) {
    perfectMatch = true;
    return 0;
  }
  if (LoLimtest == 2)
    return 0;

  //right-side case
  int UPLimtest = ID_Comparator(ExistentIDs - 1, Comparedbuffer, handshake);
  if (UPLimtest == 1) {
    perfectMatch = true;
    return ExistentIDs - 1;
  }
  if (UPLimtest == 3)
    return ExistentIDs;

  // Doing Aproximated binary search
  int i = 0, j = ExistentIDs, mid = 0;
  while (i < j) {
    mid = (i + j) / 2;

    if (ID_Comparator(mid, Comparedbuffer, handshake) == 1) {
      perfectMatch = true;
      return mid;
    }

    /* If target is less than array element,then search in left */
    if (ID_Comparator(mid, Comparedbuffer, handshake) == 2) {

      // If target is greater than previous, return closest place
      if (mid > 0 && (ID_Comparator((mid - 1), Comparedbuffer, handshake) == 3))
        return mid;
      j = mid;
    }
    /* Repeat for left half */

    // If target is greater than mid and next, return closes place
    else {
      if (mid < ExistentIDs - 1 && (ID_Comparator((mid + 1), Comparedbuffer, handshake) == 2))
        return mid + 1;
      // update i
      i = mid + 1;
    }
  }
  // Only single element left after search
  perfectMatch = (ID_Comparator(mid, Comparedbuffer, handshake) == 1) ? true : false;
  return mid;
}

// -------------------------------------------------------------

int AddorDel_OfflineDB(bool mode) {  //add 1 del 0
  String ordered_ID_buffer;
  int IDcounter = 0;
  int ADDidx;
  int LastPosition;
  IDs_in_database();
  ADDidx = SD_BinSearch_APROX(ExistentIDs, OfflineDB_Updater_buffer, 0, perfectMatch);

  Serial.println(SD_BinSearch_APROX(ExistentIDs, OfflineDB_Updater_buffer, 0, perfectMatch));
  Serial.println(perfectMatch);
  if (mode) {
    Serial.println("AddID_to_OfflineDB");
    if (perfectMatch) {
      Serial.println("The card is already in the system AddID_to_OfflineDB()");
      return -1;  //The card is already in the system
    }
    File file = SPIFFS.open("/IDs.txt", FILE_READ);
    if (!file || file.isDirectory()) {
      Serial.println("- failed to open file for reading  AddID_to_OfflineDB()");
      return -13;  //failed to open file for reading
    }
    IDcounter = 0;
    while (file.available() != 0) {  // j represents the amount of chars until the end of the file.
      while (ordered_ID_buffer.length() < 128 && file.available() != 0) {
        if (IDcounter == ADDidx) {
          for (int i = 0; i < 8; i++) {
            ordered_ID_buffer += (char)OfflineDB_Updater_buffer[i];
          }
        }
        for (int i = 0; i < 8; i++) {
          ordered_ID_buffer += (char)file.read();
        }
        IDcounter++;
      }
      // empty into new file here.
      LastPosition = file.position();
      file = SPIFFS.open("/IDs_copy.txt", FILE_APPEND);
      if (!file) {
        Serial.println("- failed to open file for appending   AddID_to_OfflineDB()");
        return -14;  //failed to open file for appending
      }
      Serial.println(ordered_ID_buffer);
      file.print(ordered_ID_buffer);
      file.close();
      file = SPIFFS.open("/IDs.txt", FILE_READ);
      if (!file || file.isDirectory()) {
        Serial.println("- failed to open file for reading  AddID_to_OfflineDB()");
        return -13;  //failed to open file for reading
      }
      file.seek(LastPosition);
      ordered_ID_buffer = "";
    }
    file.close();
    deleteFile(SPIFFS, "/IDs.txt");
    //listDir(SPIFFS, "/", 0);
    if (!SPIFFS.rename("/IDs_copy.txt", "/IDs.txt"))
      return -15;
    /*listDir(SPIFFS, "/", 0);
    readFile(SPIFFS, "/IDs.txt");
    readFile(SPIFFS, "/IDs_copy.txt");*/
    return 1;  // all OK

  } else {  //Del from offlineDB-----------------------
    Serial.println("Del from offlineDB");
    if (perfectMatch == 0) {
      Serial.println("The card is NOT in the system DEL_OfflineDB()");
      return -2;  //The card is NOT in the system
    }
    File file = SPIFFS.open("/IDs.txt", FILE_READ);
    if (!file || file.isDirectory()) {
      Serial.println("- failed to open file for reading  AddID_to_OfflineDB()");
      return -13;  //failed to open file for reading
    }
    IDcounter = 0;
    while (file.available()) {  // j represents the amount of chars until the end of the file.
      while (ordered_ID_buffer.length() < 128 && file.available() > 0) {
        if (IDcounter == ADDidx) {  // for erasing a card.
          byte ErasedCard[DATA_TAG_SIZE];
          for (int i = 0; i < 8; i++)
            ErasedCard[i] = (char)file.read();
        }
        for (int i = 0; i < 8; i++) {
          ordered_ID_buffer += (char)file.read();
        }
        IDcounter++;
      }
      // empty into new file here.
      LastPosition = file.position();
      file = SPIFFS.open("/IDs_copy.txt", FILE_APPEND);
      if (!file) {
        Serial.println("- failed to open file for appending   AddID_to_OfflineDB()");
        return -14;  //failed to open file for appending
      }
      Serial.println(ordered_ID_buffer);
      file.print(ordered_ID_buffer);
      file.close();
      file = SPIFFS.open("/IDs.txt", FILE_READ);
      if (!file || file.isDirectory()) {
        Serial.println("- failed to open file for reading  AddID_to_OfflineDB()");
        return -13;  //failed to open file for reading
      }
      file.seek(LastPosition);
      ordered_ID_buffer = "";
    }
    file.close();
    deleteFile(SPIFFS, "/IDs.txt");
    //listDir(SPIFFS, "/", 0);
    if (!SPIFFS.rename("/IDs_copy.txt", "/IDs.txt"))
      return -15;
    /*listDir(SPIFFS, "/", 0);
    readFile(SPIFFS, "/IDs.txt");
    readFile(SPIFFS, "/IDs_copy.txt");*/
    return 1;  // all OK
  }
}

void getTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    TimeVerifier--;
    return;
  }
  strftime(WebYear, 5, "%B", &timeinfo);
  strftime(WebDayofMonth, 15, "%d", &timeinfo);
  strftime(WebWeekday, 10, "%A", &timeinfo);
  strftime(WebTimeHour, 3, "%H", &timeinfo);
  strftime(WebTimeMinute, 3, "%M", &timeinfo);
  strftime(WebTimeSecond, 3, "%S", &timeinfo);
  LocalMilis = millis();
  TimeVerifier++;
  for (int i = 0; i < 10; i++) {
    Weekdaystr += WebWeekday[i];
  }
  for (int i = 0; i < 15; i++) {
    DayofMonthstr += WebDayofMonth[i];
  }
  for (int i = 0; i < 5; i++) {
    Yearstr += WebYear[i];
  }
  return;
}

String getLocalTime() {  // Problems with network faults (looks like it gets stuck(kinda rare tho))
  if (TimeVerifier < -3) {
    //call for Internetavailable()?
    return "no internet available at the time";
  }
  if (TimeVerifier < 0) {
    delay(100);
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    getTime();
  }
  if (TimeVerifier < 0) {
    return getLocalTime();
  }

  int WebtimeI = 0, Stime = 0, h = 0, m = 0;
  WebtimeI = (millis() - LocalMilis) / 1000;
  Stime = atoi(WebTimeHour) * 3600 + atoi(WebTimeMinute) * 60 + atoi(WebTimeSecond) + WebtimeI;
  if (Stime >= 3600) {
    h = Stime / 3600;
    Stime -= h * 3600;
  }
  if (Stime >= 60) {
    m = Stime / 60;
    Stime -= m * 60;
  }
  return String(h) + ":" + String(m);
}

#endif