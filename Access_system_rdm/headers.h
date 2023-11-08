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
void IsError(int error_code);                                                                       //working?
void IDextracter();                                                                                 //working
int deleteFile(fs::FS& fs, const char* path);                                                       //working
int IDs_in_database();                                                                              //working
int ID_Comparator(int SD_searching_index, byte* Comparedbuffer, byte handshake);                    //working
int SD_BinSearch_EX(int startSDidxval, int endSDidxval, char* Comparedbuffer, byte handshake);      //working
int SD_BinSearch_APROX(int ExistentIDs, byte* Comparedbuffer, byte handshake, bool& perfectMatch);  //working
int AddorDel_OfflineDB(bool mode);                                                                  //working
int getTimeNTPsv();
int Extractstrtime(int DesiredTime);
int getLocalTimeandRecord(int mode);
int getAnyDate(int NewDateDiffSec);
void firebase_init();
int initIDinFireBase(const char* IDInit);
int UpdateIDFirebase(char* IDtoUpdate);
int IsEmptyFirebase(const char* nodePath);
int IsUpdaterbufferEmptyFirebase();
int DelNodeFirebase(const char* nodePath);
int SetRecordFirebase(int mode);
int UpdateRecords();
int DeleteOldRecords();
int deleteFile(fs::FS& fs, const char* path);
void readFile(fs::FS& fs, const char* path);
void IRAM_ATTR Button1ISR();
void IRAM_ATTR Button2ISR();
void IRAM_ATTR Button3ISR();
void IRAM_ATTR rdmISR();  //working
void IRAM_ATTR onTimer();


void listDir(fs::FS& fs, const char* dirname, uint8_t levels);
void readFile(fs::FS& fs, const char* path);

void def_scr() {  //default screen, may become an animation, but idk
  getLocalTimeandRecord(0);
  Extractstrtime(3);
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Escanee_una_tarjeta, 124, 15, SSD1306_WHITE);
  display.drawBitmap(3, 19, epd_bitmap_Logos, 84, 41, SSD1306_WHITE);
  display.setCursor(87, 22);
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS)) {
    // Print your text
    display.print(LocalHour);
    display.print(":");
    display.print(LocalMinute);
    display.drawBitmap(91, 36, epd_bitmap_No_wifi, 25, 21, SSD1306_WHITE);
  } else {
    display.drawBitmap(91, 36, epd_bitmap_Wifi, 25, 20, SSD1306_WHITE);
    display.print(HourBuffer);
  }
  display.display();
}

void Access_granted_scr() {
  //  tone(BUZZER_PIN, 1200, 175);
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Acceso_concedido, 124, 15, SSD1306_WHITE);
  display.drawBitmap(8, 23, epd_bitmap_Tiempo_restante_acceso_concedido, 111, 27, SSD1306_WHITE);
  for (int progress = 0; progress < 20; progress++) {
    display.fillRect(10, 36, map(progress, 0, 20, 0, 107), 12, SSD1306_WHITE);
    if (progress < 20) {
      delay(500);
      display.display();
    }
  }
  ssrfid.flush();
}

void Access_denied_scr() {
  //  tone(BUZZER_PIN, 1200, 85);
  //  tone(BUZZER_PIN, 750, 85);
  display.clearDisplay();
  delay(1000);
  display.drawBitmap(2, 0, epd_bitmap_Acceso_denegado, 124, 15, SSD1306_WHITE);
  display.drawBitmap(3, 19, epd_bitmap_Logos, 84, 41, SSD1306_WHITE);
  display.drawBitmap(89, 21, epd_bitmap_X, 35, 35, SSD1306_WHITE);
  display.display();
  ssrfid.flush();
}

void Modo_Agregar_IDscr() {
  //  tone(BUZZER_PIN, 1200, 85);
  //  tone(BUZZER_PIN, 750, 85);
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Modo_agregar, 124, 15, SSD1306_WHITE);
  display.drawBitmap(13, 19, epd_bitmap_La_sig_tarjeta, 102, 9, SSD1306_WHITE);
  display.drawBitmap(18, 30, epd_bitmap_sera_a_adida, 91, 13, SSD1306_WHITE);
  display.drawBitmap(27, 48, epd_bitmap_A_firebase, 75, 9, SSD1306_WHITE);
  display.display();
}

void Modo_Eliminar_IDscr() {
  //  tone(BUZZER_PIN, 1200, 85);
  //  tone(BUZZER_PIN, 750, 85);
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Modo_eliminar_ID, 124, 15, SSD1306_WHITE);
  display.drawBitmap(13, 19, epd_bitmap_La_sig_tarjeta, 102, 9, SSD1306_WHITE);
  display.drawBitmap(11, 34, epd_bitmap_sera_eliminada, 106, 9, SSD1306_WHITE);
  display.drawBitmap(23, 48, epd_bitmap_de_firebase, 81, 9, SSD1306_WHITE);
  display.display();
}

void Modo_Agregar_ID_Timescr() {
  //  tone(BUZZER_PIN, 1200, 85);
  //  tone(BUZZER_PIN, 750, 85);
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Modo_agregar, 124, 15, SSD1306_WHITE);
  display.drawBitmap(9, 25, epd_bitmap_Tiempo_restante, 112, 9, SSD1306_WHITE);
  display.setCursor(49, 33);
  display.print(TimeRemaining);
  display.print("MIN");
  display.setCursor(32, 47);
  display.print(OfflineDB_Updater_buffer);
  display.display();
}

void Modo_Eliminar_ID_Timescr() {
  //  tone(BUZZER_PIN, 1200, 85);
  //  tone(BUZZER_PIN, 750, 85);
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Modo_eliminar_ID, 124, 15, SSD1306_WHITE);
  display.drawBitmap(8, 18, epd_bitmap_Tiempo_restante, 112, 9, SSD1306_WHITE);
  display.setCursor(49, 33);
  display.print(TimeRemaining);
  display.print("MIN");
  display.setCursor(32, 47);
  display.print(OfflineDB_Updater_buffer);
  display.display();
}

void Operacionscr(int mode) {
  //  tone(BUZZER_PIN, 1200, 85);
  //  tone(BUZZER_PIN, 750, 85);
  display.clearDisplay();
  if (mode == 1)
    display.drawBitmap(27, 11, epd_bitmap_Operacion_realizada_con_exito, 76, 40, SSD1306_WHITE);
  else
    display.drawBitmap(27, 11, epd_bitmap_Operacion_realizada_sin_exito, 76, 40, SSD1306_WHITE);
  //tiempo restante
  display.display();
}

void Startupscr() {
  display.clearDisplay();
  display.drawBitmap(16, 14, epd_bitmap_Itver, 96, 35, SSD1306_WHITE);
  display.display();
}

void WifiManagerscr() {
  display.clearDisplay();
  display.drawBitmap(2, 0, epd_bitmap_Se_requiere_Wifi, 124, 15, SSD1306_WHITE);
  display.drawBitmap(7, 23, epd_bitmap_Conectese_a, 86, 9, SSD1306_WHITE);
  display.drawBitmap(8, 40, epd_bitmap_ConnectWifi, 84, 9, SSD1306_WHITE);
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

void IDextracter() {
  int buffer_index = 0;
  for (;;) {
    int ssvalue = ssrfid.read();
    if (ssvalue == -1)
      continue;

    reading_buffer[buffer_index++] = ssvalue;

    if (ssvalue == END_DATA) {
      rdm_isr_trigger = false;
      buffer_index = 0;
      break;
    }
  }
  if (AddMode || DelMode) {
    for (int i = 0; i < 8; i++)
      OfflineDB_Updater_buffer[i] = reading_buffer[i + 2];
    for (int i = 0; i < 8; i++)
      Serial.print(OfflineDB_Updater_buffer[i]);
    if (AddMode && (SD_BinSearch_EX(0, ExistentIDs, reading_buffer, 2) > 0)) {
      Operacionscr(0);
      return;
    }
    bool allAlphanumeric = true;
    for (int i = 0; i < strlen(OfflineDB_Updater_buffer); i++) {
      if (!isAlphaNumeric(OfflineDB_Updater_buffer[i])) {
        allAlphanumeric = false;
        break;
      }
    }
    if (allAlphanumeric) {
      Firebase_Buffer_Obtained = true;
      TimeRemaining = 2;
    }
    return;
  }
  return;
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

int ID_Comparator(int SD_searching_index, char* Comparedbuffer, byte handshake) {  //works ONLY with the readed card, (might fix.) -1 failed to open file for reading
  //all this  opening and closing bs might be slow af. can upgrade timers by not opening and closing files each time you compare. (pending)
  File file = SPIFFS.open("/IDs.txt", FILE_READ);
  if (!file || file.isDirectory()) {
    Serial.println("- failed to open file for reading ID_Comparator ");
    IsError(-102);
    return -1;
  }

  file.seek(SD_searching_index * DATA_TAG_SIZE);
  int coincidencias = 0;
  char IDSD[DATA_TAG_SIZE];  // ID from the offline DB, doesnt include handshake bytes.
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

int SD_BinSearch_EX(int startSDidxval, int endSDidxval, char* Comparedbuffer, byte handshake) {  //used for fast finding.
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

int SD_BinSearch_APROX(int ExistentIDs, char* Comparedbuffer, byte handshake, bool& perfectMatch) {  //used for adding and deleting IDs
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

int getTimeNTPsv() {
  if (!getLocalTime(&timeinfo)) {  // get Local Time and getLocalTimeandRecord are NOT the same
    Serial.println("Failed to obtain time");
    return -1;
  }
  TimeatNTPsync = millis();
  return 1;
}
/* 0 for only updating the hour (used in onscreen clock)
 1 for normal record 2 for adding 3 for erasing (only with wifi)


*/

int Extractstrtime(int DesiredTime) {
  char formattedTime[20];  // Temporary character array for formatted time
  if (DesiredTime == 1) {
    strftime(formattedTime, sizeof(formattedTime), "%a, %b %d %Y", &timeinfo);
    MDYDate = formattedTime;
    Serial.println(MDYDate);
  }
  if (DesiredTime == 2) {
    strftime(formattedTime, sizeof(formattedTime), "%d-%m-%Y", &timeinfo);
    TodaysDateBuffer = formattedTime;
    Serial.println(TodaysDateBuffer);
  }
  if (DesiredTime == 3) {
    strftime(formattedTime, sizeof(formattedTime), "%R", &timeinfo);
    HourBuffer = formattedTime;
    Serial.println(HourBuffer);
  }
  return 1;
}

int getLocalTimeandRecord(int mode) {
  String StringIDbuffer;
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS)) {  //no net available, going with offline estimate
    Serial.println("no internet available at the time proceeding with offline time");
    int TimeSinceLastSync = 0, Stime = 0;
    TimeSinceLastSync = (millis() - TimeatNTPsync) / 1000;
    Stime = timeinfo.tm_hour * 3600 + timeinfo.tm_min * 60 + timeinfo.tm_sec + TimeSinceLastSync;
    if (Stime >= 3600) {
      LocalHour = Stime / 3600;
      Stime -= LocalHour * 3600;
    }
    if (Stime >= 60) {
      LocalMinute = Stime / 60;
      Stime -= LocalMinute * 60;
    }
    StringIDbuffer = "";
    for (int i = 0; i < DATA_TAG_SIZE; i++) {
      StringIDbuffer += char(reading_buffer[i + 2]);
    }
    if (mode == 1)
      DateBuffer = String("On " + MDYDate + " at " + LocalHour + ":" + LocalMinute + " " + StringIDbuffer + " was granted access to " + PLACENAME + "\n");
    WiFi.reconnect();
    return 1;
  } else {  //net available
    Serial.println("internet available at the time proceeding with get to ntp server");
    if (!getTimeNTPsv())
      return -1;
    char formattedTime[20];
    Extractstrtime(1);
    Extractstrtime(3);
    switch (mode) {
      case 0:  // date for oled panel
        LocalHour = timeinfo.tm_hour;
        LocalMinute = timeinfo.tm_min;
        break;
      case 1:  // The door just got open
        StringIDbuffer = "";
        for (int i = 0; i < DATA_TAG_SIZE; i++) {
          StringIDbuffer += char(reading_buffer[i + 2]);
        }
        DateBuffer = String("On " + MDYDate + " at " + HourBuffer + " " + StringIDbuffer + " was granted access to " + PLACENAME "\n");
        break;
      case 2:  // card is added
        StringIDbuffer = "";
        for (int i = 0; i < DATA_TAG_SIZE; i++) {
          StringIDbuffer += OfflineDB_Updater_buffer[i];
        }
        DateBuffer = String("On " + MDYDate + " at " + HourBuffer + " " + StringIDbuffer + " was erased from the database\n");
        break;
      case 3:  // card is erased
        StringIDbuffer = "";
        for (int i = 0; i < DATA_TAG_SIZE; i++) {
          StringIDbuffer += OfflineDB_Updater_buffer[i];
        }
        DateBuffer = String("On " + MDYDate + " at " + HourBuffer + " " + StringIDbuffer + " was added to the database\n");
        break;
    }
    return 2;
  }
}

int getAnyDate(int NewDateDiffSec) {
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS))
    return -1;
  if (!getTimeNTPsv())
    return -1;
  time_t unixTime = mktime(&timeinfo);
  time_t NewUnixTime = unixTime - NewDateDiffSec;
  struct tm* newTimeinfo = localtime(&NewUnixTime);
  char formattedTime[20];
  strftime(formattedTime, sizeof(formattedTime), "%D", newTimeinfo);
  DateBuffer = formattedTime;
  return 1;
}

void firebase_init() {
  // Assign the api key (required)
  config.api_key = API_KEY;

  // Assign the user sign in credentials
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  // Assign the RTDB URL (required)
  config.database_url = DATABASE_URL;

  Firebase.reconnectWiFi(true);
  fbdo.setResponseSize(4096);

  // Assign the callback function for the long running token generation task */
  config.token_status_callback = tokenStatusCallback;  //see addons/TokenHelper.h

  // Assign the maximum retry of token generation
  config.max_token_generation_retry = 5;

  // Initialize the library with the Firebase authen and config
  Firebase.begin(&config, &auth);

  // Getting the user UID might take a few seconds
  Serial.println("Getting User UID");
  while ((auth.token.uid) == "") {
    ESP.restart();
    Serial.print('.');
    delay(1000);
  }
  // Print user UID
  uid = auth.token.uid.c_str();
  Serial.print("User UID: ");
  Serial.println(uid);

  // Update database path
  databasePath = "/";
  databasePath += PLACENAME;
  IDPath = databasePath + "/IDs";
  RecordsPath = databasePath + "/Records";
}

int initIDinFireBase(const char* IDInit) {
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS))
    return -3;
  IDs_json.add("Nombre", "");             // updated in FB by admin
  IDs_json.add("Numero_de_control", "");  // updated in FB by admin
  IDs_json.add("ID_de_la_tarjeta", "");
  IDs_json.add("Numero_de_telefono", "");  // updated in FB by admin

  String jsonStr;
  IDs_json.toString(jsonStr, true);
  Serial.println(jsonStr);
  if (!Firebase.ready())
    return -2;
  Serial.println((IDPath + "/" + String(IDInit).c_str()));
  if (Firebase.setJSON(fbdo, (IDPath + "/" + String(IDInit)).c_str(), IDs_json)) {
    Serial.println("PASSED");
    Serial.println("PATH: " + fbdo.dataPath());
    Serial.println("TYPE: " + fbdo.dataType());
    Serial.println("ETag: " + fbdo.ETag());
    Serial.print("VALUE: ");
    printResult(fbdo);  //see addons/RTDBHelper.h
    Serial.println("------------------------------------");
    Serial.println();
    IDs_json.clear();
    return 1;
  } else {
    Serial.println("FAILED");
    Serial.println("REASON: " + fbdo.errorReason());
    Serial.println("------------------------------------");
    Serial.println();
    IDs_json.clear();
    return -1;
  }
}

int UpdateIDFirebase(char* IDtoUpdate) {  //use this after IsEmptyFirebase
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS))
    return -3;
  if (!Firebase.ready())
    return -2;
  // Construct the desired path
  String fullPath = IDPath + "/" + String(IDtoUpdate) + "/ID_de_la_tarjeta";
  if (Firebase.setString(fbdo, fullPath.c_str(), OfflineDB_Updater_buffer)) {
    Serial.println("PASSED");
    Serial.println("PATH: " + fbdo.dataPath());
    Serial.println("------------------------------------");
    Serial.println();
    return 1;
  } else {
    Serial.println("FAILED");
    Serial.println("REASON: " + fbdo.errorReason());
    Serial.println("------------------------------------");
    Serial.println();
    return -1;
  }
}

int IsEmptyFirebase(const char* nodePath) {
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS))
    return -3;
  if (!Firebase.ready())
    return -2;
  if (Firebase.getString(fbdo, nodePath)) {
    if (fbdo.stringData() != "") {
      Serial.println("PASSED");
      Serial.println("PATH: " + fbdo.dataPath());
      Serial.println("Value is not empty: " + fbdo.stringData());
      Serial.println("------------------------------------");
      Serial.println();
      return 0;
    } else {
      // The value is empty
      Serial.println("Value is empty.");
      Serial.println("------------------------------------");
      Serial.println();
      return 1;
    }
  } else {
    Serial.println("FAILED");
    Serial.println("REASON: " + fbdo.errorReason());
    Serial.println("------------------------------------");
    Serial.println();
    return -1;
  }
}

int IsUpdaterbufferEmptyFirebase() {
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS))
    return -3;
  if (!Firebase.ready())
    return -2;
  String BasePath = IDPath + "/" + OfflineDB_Updater_buffer;
  String NCPath = BasePath + "/Numero_de_control";
  String NamePath = BasePath + "/Nombre";
  String TelPath = BasePath + "/Numero_de_telefono";
  if (IsEmptyFirebase(NamePath.c_str()) && IsEmptyFirebase(NCPath.c_str()) && IsEmptyFirebase(TelPath.c_str())) {
    return 1;
  }
  return 0;
}

int DelNodeFirebase(const char* nodePath) {
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS))
    return -3;
  if (!Firebase.ready())
    return -2;
  if (Firebase.deleteNode(fbdo, nodePath)) {
    Serial.println("Node deleted successfully");
  } else {
    Serial.println("Failed to delete node");
  }
}

int SetRecordFirebase(int mode) {  //1 normal 2 sync
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS)) {
    File file = SPIFFS.open("/Records.txt", FILE_APPEND);
    if (!file) {
      Serial.println("- failed to open file for appending SetRecordFirebase");
      return -14;  //failed to open file for appending
    }
    if (!getLocalTimeandRecord(1))
      return -1;
    file.print(DateBuffer);
    file.close();
    return -3;
  }
  if (!Firebase.ready())
    return -2;
  String SetRecordPath;
  if (!getLocalTimeandRecord(mode))
    return -1;
  Extractstrtime(2);
  Extractstrtime(3);
  Records_Json.add("-", DateBuffer);
  SetRecordPath = RecordsPath + "/" + TodaysDateBuffer + "/" + HourBuffer;
  if (Firebase.setJSON(fbdo, SetRecordPath.c_str(), Records_Json)) {
    Serial.println("PASSED");
    Serial.println("PATH: " + fbdo.dataPath());
    Serial.println("------------------------------------");
    Serial.println();
    Records_Json.clear();
    return 1;
  } else {
    Serial.println("FAILED");
    Serial.println("REASON: " + fbdo.errorReason());
    Serial.println("------------------------------------");
    Serial.println();
    Records_Json.clear();
    return -1;
  }
  return 1;
}

int UpdateRecords() {
  if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS))
    return -3;
  if (!Firebase.ready())
    return -2;
  if (!SPIFFS.exists("/Records.txt"))
    return 2;
  String SetRecordPath;
  int counter = 0;
  //decrypt, create strings, send strings, until files empty, then delete file
  File file = SPIFFS.open("/Records.txt", FILE_READ);
  if (!file || file.isDirectory()) {
    Serial.println("- failed to open file for reading Update records");
    return -13;  //failed to open file for reading
  }
  if (file) {
    Records_Json.clear();
    char buffer[80];
    while (file.available()) {
      int bytesRead = file.readBytesUntil('\n', buffer, sizeof(buffer));
      buffer[bytesRead] = '\0';
      counter++;
      Serial.println(counter);
      Serial.println(buffer);
      if (bytesRead > 0) {
        if (!getLocalTimeandRecord(0))
          return -1;
        Extractstrtime(2);
        Records_Json.add("-", buffer);
        SetRecordPath = RecordsPath + "/" + TodaysDateBuffer + "/Offline/" + counter;
        if (Firebase.setJSON(fbdo, SetRecordPath.c_str(), Records_Json)) {
          Serial.println("PASSED");
          Serial.println("PATH: " + fbdo.dataPath());
          Serial.println("------------------------------------");
          Serial.println();
          Records_Json.clear();
        } else {
          Serial.println("FAILED");
          Serial.println("REASON: " + fbdo.errorReason());
          Serial.println("------------------------------------");
          Serial.println();
          Records_Json.clear();
          return -1;
        }
      }
    }
  }
  file.close();
  deleteFile(SPIFFS, "/Records.txt");
  return 1;
}

int DeleteOldRecords() {
  String OldRecordsPath;
  String ExactOldRecordsPath;
  OldRecordsPath = RecordsPath;
  getAnyDate(16 * 86400);
  ExactOldRecordsPath = OldRecordsPath + "/" + DateBuffer;
  DelNodeFirebase(OldRecordsPath.c_str());
  getAnyDate(17 * 86400);
  ExactOldRecordsPath = OldRecordsPath + "/" + DateBuffer;
  DelNodeFirebase(OldRecordsPath.c_str());
  getAnyDate(18 * 86400);
  ExactOldRecordsPath = OldRecordsPath + "/" + DateBuffer;
  DelNodeFirebase(OldRecordsPath.c_str());
  ExactOldRecordsPath = OldRecordsPath + "/31-12-1969";
  DelNodeFirebase(OldRecordsPath.c_str());
  //add Del of buggy/wrong records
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

void IRAM_ATTR Button1ISR() {
  Button1_Time = millis();
  if (Button1_Time - Last_Button1_Time > 250) {
    Button1_Flag = true;
    Last_Button1_Time = Button1_Time;
  }
}

void IRAM_ATTR Button2ISR() {
  Button2_Time = millis();
  if (Button2_Time - Last_Button2_Time > 250) {
    Button2_Flag = true;
    Last_Button2_Time = Button2_Time;
  }
}

void IRAM_ATTR Button3ISR() {
  Button3_Time = millis();
  if (Button3_Time - Last_Button3_Time > 250) {
    Button3_Flag = true;
    Last_Button3_Time = Button3_Time;
  }
}

void IRAM_ATTR onTimer() {
  OneMinTimerFlag = true;
  OneDaytimerFlag--;
}


#endif