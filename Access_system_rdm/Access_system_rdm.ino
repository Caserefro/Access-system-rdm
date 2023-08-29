#include "C:\Users\caser\Documents\GitHub\Access-system-rdm\Access_system_rdm\headers.h"

void setup() {  //SETUP---------------------------------------------------------------------------------
  Serial.begin(115200);
  OfflineDB_Updater_buffer[9] = '\0';  //not so smart fix
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    IsError(-101);
  }
  // Clear the display buffer.
  display.clearDisplay();
  display.setRotation(0);
  // put turning on screen----------------------
  Serial.print("Turning ON");
  pinMode(ISR_PINJ2, INPUT);
  attachInterrupt(ISR_PINJ2, rdmISR, RISING);
  pinMode(BUTTON1_PIN, INPUT_PULLUP);
  pinMode(BUTTON2_PIN, INPUT_PULLUP);
  pinMode(BUTTON3_PIN, INPUT_PULLUP);
  attachInterrupt(BUTTON1_PIN, Button1ISR, FALLING);
  attachInterrupt(BUTTON2_PIN, Button2ISR, FALLING);
  attachInterrupt(BUTTON3_PIN, Button3ISR, FALLING);
  //pinMode(BUZZER_PIN, OUTPUT);

  //timers
  timer = timerBegin(0, 80, true);              // timer 0, MWDT clock period = 12.5 ns * TIMGn_Tx_WDT_CLK_PRESCALE -> 12.5 ns * 80 -> 1000 ns = 1 us, countUp
  timerAttachInterrupt(timer, &onTimer, true);  // edge (not level) triggered
  timerAlarmWrite(timer, 60 * 1000000, true);   // 1000000 * 1 us = 1 s, autoreload true
  timerAlarmEnable(timer);                      // enable
  ssrfid.begin(9600);
  ssrfid.listen();

  if (!SPIFFS.begin(FORMAT_SPIFFS_IF_FAILED)) {
    Serial.println("SPIFFS Mount Failed");
    return;
  }
  bool wmres;
  wmres = wm.autoConnect("ConnectWIFI");
  if (!wmres) {
    Serial.println("Failed to connect -- Wifi MANAGER SCREEN");
    // should open wm config then restart after the time out.
    ESP.restart();
  } else {
    //if you get here you have connected to the WiFi
    Serial.println("connected	<(￣︶￣)>");
    delay(100);
  }
  firebase_init();
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  if (!getTimeNTPsv())
    ESP.restart();

  xTaskCreatePinnedToCore(
    Thread2,   /* Task function. */
    "Thread2", /* name of task. */
    10000,     /* Stack size of task */
    NULL,      /* parameter of the task */
    1,         /* priority of the task */
    &Task2,    /* Task handle to keep track of created task */
    1);        /* pin task to core 0 */
  delay(500);

  //debug------------------
  deleteFile(SPIFFS, "/IDs.txt");
  deleteFile(SPIFFS, "/IDs_copy.txt");
  File ID_Offline_DataBase = SPIFFS.open("/IDs.txt", FILE_WRITE);
  if (!ID_Offline_DataBase) {
    Serial.println("- failed to open file for writing");
    IsError(-102);
    return;
  }
  ID_Offline_DataBase.print("0020000100200002002000030020000400200005002000060020000700200008002000090023435A003677D10046F7920046F7930047F7940047F79500489BA400489CA400489FFF0048CBF4008F4E3300D0447A00BB3CFBFFFFFFFF");
  ID_Offline_DataBase.close();
  //debug
  IDs_in_database();
  //debug------------------
}
//Thread#1: *****************************************************************************************************
void loop() {
  if (rdm_isr_trigger) {
    //tone(15, 1200, 175);
    IDextracter(0);
    for (int i = 0; i < 8; i++) {
      Serial.print(reading_buffer[i + 2]);
    }
    if (SD_BinSearch_EX(0, ExistentIDs, reading_buffer, 2)) {
      Serial.println("exito maximooooooo");
      delay(1000);
      makeRecord = 1;
      TimeRemaining = 2;
      //Access_granted_scr();
      //DAC tone
      //motor output
    } else {
      Serial.println("bruh");
      delay(1000);
      //Access_denied_scr();
    }
  }
  if (Button1_Flag) {
    Serial.println("boton1");
    Serial.println("OH BOYE");
    Button1_Flag = false;
  }
  if (Button2_Flag) {
    Serial.println("boton2");
    /*WiFi.disconnect();
      //reset settings - for testing
      //wm.resetSettings();
      // set configportal timeout
      wm.setConfigPortalTimeout(timeout);

      if (!wm.startConfigPortal("OnDemandAP")) {
        Serial.println("failed to connect and hit timeout");
        delay(3000);
        //reset and try again, or maybe put it to deep sleep
        ESP.restart();
        delay(5000);
      }
      //if you get here you have connected to the WiFi
      Serial.println("connected	<(￣︶￣)>");*/
    Button2_Flag = false;
  }
  if (Button3_Flag) {
    if (DelMode == true) {
      DelMode = false;
      TimeRemaining = 0;
    } else {
      if (AddMode == true) {
        AddMode = false;
        DelMode = true;
        TimeRemaining = 2;
        Serial.println("Deletin time");
      } else {
        Serial.println("boton3");
        AddMode = true;
        TimeRemaining = 2;
        Serial.println("Addin time");
      }
    }
    Button3_Flag = false;
  }
}


//Thread#2: **********************************************************************************
void Thread2(void* pvParameters) {
  for (;;) {
    if (OneMinTimerFlag) {
      if (!getLocalTimeandRecord(0))
        continue;
      if (QRShowing > 2) {
        Serial.print("This is a QR code");
        QRShowing = 0;
        if (AddMode || DelMode)
          TimeRemaining--;
      } else {
        if ((WiFi.status() != WL_CONNECTED) && (WiFi.status() != WL_IDLE_STATUS)) {  // this is OLED defscreen
          Serial.print(LocalHour);
          Serial.print(":");
          Serial.print(LocalMinute);
          Serial.println(" NO Net available");  // wifi logo
        }
        Serial.println(HourBuffer);
        Serial.println(" Net available");  //  wifi logo
        QRShowing++;
        if (AddMode || DelMode) {  // this is MODIFIED OLED SCREEN
          Serial.print("Time remaining : ");
          Serial.print(TimeRemaining);
          TimeRemaining--;
        }
      }
      OneMinTimerFlag = false;
    }
    if (makeRecord > 0) {
      SetRecordFirebase(makeRecord);
      makeRecord = 0;
    }
    if ((AddMode || DelMode) && TimeRemaining < 0) {
      if (AddMode) {
        Serial.println("ADD");
      }else{
        Serial.println("DEL ");
      }
      Serial.println("Exito en la operacion");
      AddMode = 0;
      DelMode = 0;
    }

    if (OneDaytimerFlag <= 0) {
      // do  daily sync
      if (!UpdateRecords() || !DeleteOldRecords())
        OneDaytimerFlag = 15;
      OneDaytimerFlag = 1440;
    }
  }
}
/*void loop() {  //LOOP-----------------------------------------------------------------------------------------------------------
  if (Button1_Flag) {
    Serial.println("boton1");
    //initIDinFireBase(OfflineDB_Updater_buffer);
    Serial.println(AddorDel_OfflineDB(0));
    Button1_Flag = false;
    /*Serial.println(SetRecordFirebase(1));
    readFile(SPIFFS, "/Records.txt");
  }
  if (Button2_Flag) {
    Serial.println("boton2");
    WiFi.disconnect();
    //reset settings - for testing
    //wm.resetSettings();
    // set configportal timeout
    wm.setConfigPortalTimeout(timeout);

    if (!wm.startConfigPortal("OnDemandAP")) {
      Serial.println("failed to connect and hit timeout");
      delay(3000);
      //reset and try again, or maybe put it to deep sleep
      ESP.restart();
      delay(5000);
    }
    //if you get here you have connected to the WiFi
    Serial.println("connected	<(￣︶￣)>");
    Button2_Flag = false;
  }
  if (Button3_Flag) {
    Serial.println("boton3");
    Serial.println(AddorDel_OfflineDB(1));
    /*readFile(SPIFFS, "/Records.txt");
    Serial.println(UpdateRecords());*/
/*Serial.println(IsUpdaterbufferEmptyFirebase());
    UpdateIDFirebase(OfflineDB_Updater_buffer);
    Serial.println(IsUpdaterbufferEmptyFirebase());
    Button3_Flag = false;
  }
  if (OneDaytimerFlag <= 0) {
    // do  daily sync
    getLocalTimeandRecord(1);
    Serial.println(DateBuffer);
    OneDaytimerFlag = 1440;
  }
  if (OneMinTimerFlag) {
    // do  oled sync
    getLocalTimeandRecord(0);
    Serial.print(LocalHour);
    Serial.print(":");
    Serial.println(LocalMinute);
    OneMinTimerFlag = false;
  }
  def_scr();
  if (rdm_isr_trigger) {
    //tone(15, 1200, 175);
    IDextracter(0);
    for (int i = 0; i < 8; i++) {
      Serial.print(reading_buffer[i + 2]);
    }
    if (SD_BinSearch_EX(0, ExistentIDs, reading_buffer, 2)) {
      Access_granted_scr();
    } else {
      Access_denied_scr();
      delay(4000);
    }
  }
}*/
//void loop() { //LOOP-----------------------------------------------------------------------------------------------------------
//  def_scr();
//  if (rdm_isr_trigger) { //normal reading mode.
//   // tone(BUZZER_PIN, 1200, 175);
//    IDextracter ();
//    IDs_in_database();//bloatware it being here. pls move **** moved, although kinda bloat.
//    for (int i = 0; i < 8; i++) {
//      Serial.print(reading_buffer[i + 2]);
//    }
//    Serial.print(ExistentIDs);
//    Serial.print(FindID(0, ExistentIDs));
//    if (FindID(0, ExistentIDs) > 0) {
//      Access_granted_scr();
//    } else {
//      Access_denied_scr();
//      delay(4000);
//    }
//  }
//  for (int AddTime = millis(); button_trig == true && millis() - AddTime >= 600000;) { // enter adding mode
//    // Add_mode_scr();
//    if (rdm_isr_trigger) { // if card is read save and get out.
//      IDextracter ();
//      // save readed ID into a new array, and leave it there.
//      //upload to firebase along with an empty Name and NC variables, this ones will later be checked wih FB add sync.
//      button_trig = 0;
//    }
//  }
//  //if(local time bs == 24:00:00){ // sync each day at 00:00
//  //  Sync time
//  //}
//  if (FB_Add_sync == 2) { // once the button is pushed verify if Name and NC direction have values and get out.
//    //    if (Firebase_ADD_verifier){
//    //      AddID();
//    //       FB_Add_sync = 0;
//    //       IDs_in_database();
//    //    }
//  }
//}

/*
  Pulsado
  Esperar lectura (infinite)
  Checar si ya existe, luego la tarjeta escaneada es enviada a FB y guardada en array especial
  Start 15 min timer and go back to normal mode
  During timer add NC and name in FB.
  Timer expires
  Check if data was added, if not delete readed card and do not add
  If added, Add to offline DB

  Pulsado una segunda vez
  Esperar lectura (infinito)
  Tras lectura checar NC and name in FB, if empty, Delete from both online and Offline DB.
  If not empty do not delete.

  Firebase to do
  Check time and offline record maker 
  Make function that syncs all cards (test, probably not in production)
  make functions that add and delete IDs from the db, and also integrate those to the already existent ones
  make registers in the web
  make register cleaner in the web

*/
