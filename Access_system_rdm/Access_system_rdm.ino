#include "C:\Users\caser\Documents\GitHub\Access-system-rdm\Access_system_rdm\headers.h"

void setup() {  //SETUP---------------------------------------------------------------------------------
  Serial.begin(115200);
  pinMode(ISR_PINJ2, INPUT);
  pinMode(BUTTON1_PIN, INPUT_PULLUP);
  pinMode(BUTTON2_PIN, INPUT_PULLUP);
  pinMode(BUTTON3_PIN, INPUT_PULLUP);
  attachInterrupt(ISR_PINJ2, rdmISR, RISING);
  attachInterrupt(BUTTON1_PIN, Button1ISR, FALLING);
  attachInterrupt(BUTTON2_PIN, Button2ISR, FALLING);
  attachInterrupt(BUTTON3_PIN, Button3ISR, FALLING);
  //pinMode(BUZZER_PIN, OUTPUT);
  OfflineDB_Updater_buffer[9] = '\0';  //not so smart fix
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    IsError(-101);
  }
  display.setTextSize(1);               // Text size (1 = 6x8 pixels)
  display.setTextColor(SSD1306_WHITE);  // Text color
  // Clear the display buffer.
  display.clearDisplay();
  display.setRotation(0);
  // put turning on screen----------------------
  Startupscr();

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
    WifiManagerscr();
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
  def_scr();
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
  readFile(SPIFFS, "/IDs.txt");
}
//Thread#1: *****************************************************************************************************
void loop() {
  if (rdm_isr_trigger) {
    //tone(15, 1200, 175);
    IDextracter();  //0 or 1
    for (int i = 0; i < 8; i++) {
      Serial.print(reading_buffer[i + 2]);
    }
    Serial.println(SD_BinSearch_EX(0, ExistentIDs, reading_buffer, 2));
    if (SD_BinSearch_EX(0, ExistentIDs, reading_buffer, 2) > 0) {
      makeRecord = 1;
      //DAC tone
      //motor output
      Access_granted_scr();
      def_scr();
      rdm_isr_trigger = false;
    } else {
      Access_denied_scr();
      delay(2000);
      ssrfid.flush();
      def_scr();
      rdm_isr_trigger = false;
    }


    /*
    if (!AddMode && !DelMode) {
      if (SD_BinSearch_EX(0, ExistentIDs, reading_buffer, 2) > 0) {
        makeRecord = 1;
        //DAC tone
        //motor output
        Access_granted_scr();
        def_scr();
        rdm_isr_trigger = false;
      } else {
        Access_denied_scr();
        delay(2000);
        ssrfid.flush();
        def_scr();
        rdm_isr_trigger = false;
      }
    }
    */
  }
}


//Thread#2: **********************************************************************************
void Thread2(void* pvParameters) {
  for (;;) {
    if (Button1_Flag) {
      Serial.println("boton1");
      Serial.println("OH BOYE");
      Button1_Flag = false;
    }
    if (Button2_Flag) {
      Serial.println("boton2");
      WiFi.disconnect();
      /*//reset settings - for testing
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
      Serial.println("boton3");
      if (ButtonActiveTime < (millis() - 10000)) {
        switch (Button3TimesPressed) {
          case 0:
            Modo_Agregar_IDscr();
            Button3TimesPressed++;
            break;
          case 1:
            Modo_Eliminar_IDscr();
            Button3TimesPressed++;
            break;
          default:
            def_scr();
            Button3TimesPressed = 0;
            break;
        }
      } else {
        ButtonActiveTime = millis();
        Button3TimesPressed = 0;
      }

      /*{}
      if (DelMode == true) {
        DelMode = false;
        TimeRemaining = 0;
        Firebase_Buffer_Obtained = false;
        def_scr();
      } else {
        if (AddMode == true) {
          AddMode = false;
          DelMode = true;
          Firebase_Buffer_Obtained = false;
          Modo_Eliminar_IDscr();
        } else {
          Serial.println("boton3");
          AddMode = true;
          Firebase_Buffer_Obtained = false;
          Modo_Agregar_IDscr();
        }
      }*/
      Button3_Flag = false;
    }

    if (OneMinTimerFlag) {
      OneMinTimerFlag = false;
      if (AddMode || DelMode) {
        if (!Firebase_Buffer_Obtained) {
          if (AddMode)
            Modo_Agregar_IDscr();
          if (DelMode)
            Modo_Eliminar_IDscr();
        }
        if (Firebase_Buffer_Obtained) {
          TimeRemaining--;
          if (AddMode)
            Modo_Agregar_ID_Timescr();
          if (DelMode)
            Modo_Eliminar_ID_Timescr();
        }
        if (TimeRemaining == 0) {  // ID is parsed, and timeout MAY BE WRONG
          UpdateResult = IsUpdaterbufferEmptyFirebase();
          Serial.println("************************");
          Serial.println(UpdateResult);
          Serial.println("************************");
          if (UpdateResult == 0 && AddMode) {
            Operacionscr(0);
            String UnFinishedID = IDPath + "/" + OfflineDB_Updater_buffer;
            Serial.println(UnFinishedID);
            DelNodeFirebase(UnFinishedID.c_str());
          }
          if (UpdateResult == 1 && AddMode) {
            Operacionscr(1);
            AddorDel_OfflineDB(1);
            readFile(SPIFFS, "/IDs.txt");
          }

          if (UpdateResult == 0 && DelMode) {
            Operacionscr(0);
          }
          if (UpdateResult == 1 && DelMode) {
            Operacionscr(1);
            AddorDel_OfflineDB(0);
            readFile(SPIFFS, "/IDs.txt");
          }

          AddMode = false;
          DelMode = false;
          Firebase_Buffer_Obtained = false;
          TimeRemaining = 0;
          parsed = 0;
        }
      }
    }
    if (Firebase_Buffer_Obtained && !parsed) {
      initIDinFireBase(OfflineDB_Updater_buffer);
      UpdateIDFirebase(OfflineDB_Updater_buffer);
      if (AddMode)
        Modo_Agregar_ID_Timescr();
      if (DelMode)
        Modo_Eliminar_ID_Timescr();
      parsed = 1;
    }

    if (makeRecord > 0) {
      SetRecordFirebase(makeRecord);
      makeRecord = 0;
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
//Thread#2: **********************************************************************************
/*void Thread2(void* pvParameters) {
  for (;;) {
    if (Button1_Flag) {
      Serial.println("boton1");
      Serial.println("OH BOYE");
      Button1_Flag = false;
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
      if (DelMode == true) {
        DelMode = false;
        TimeRemaining = 0;
        Firebase_Buffer_Obtained = false;
        def_scr();
      } else {
        if (AddMode == true) {
          AddMode = false;
          DelMode = true;
          Firebase_Buffer_Obtained = false;
          Modo_Eliminar_IDscr();
        } else {
          Serial.println("boton3");
          AddMode = true;
          Firebase_Buffer_Obtained = false;
          Modo_Agregar_IDscr();
        }
      }
      Button3_Flag = false;
    }

    if (OneMinTimerFlag) {
      OneMinTimerFlag = false;
      if (AddMode || DelMode) {
        if (!Firebase_Buffer_Obtained) {
          if (AddMode)
            Modo_Agregar_IDscr();
          if (DelMode)
            Modo_Eliminar_IDscr();
        }
        if (Firebase_Buffer_Obtained) {
          TimeRemaining--;
          if (AddMode)
            Modo_Agregar_ID_Timescr();
          if (DelMode)
            Modo_Eliminar_ID_Timescr();
        }
        if (TimeRemaining == 0) {  // ID is parsed, and timeout MAY BE WRONG 
          UpdateResult = IsUpdaterbufferEmptyFirebase();
          Serial.println("************************");
          Serial.println(UpdateResult);
          Serial.println("************************");
          if (UpdateResult == 0 && AddMode) {
            Operacionscr(0);
            String UnFinishedID = IDPath + "/" + OfflineDB_Updater_buffer;
            Serial.println(UnFinishedID);
            DelNodeFirebase(UnFinishedID.c_str());
          }
          if (UpdateResult == 1 && AddMode) {
            Operacionscr(1);
            AddorDel_OfflineDB(1);
            readFile(SPIFFS, "/IDs.txt");
          }

          if (UpdateResult == 0 && DelMode) {
            Operacionscr(0);
          }
          if (UpdateResult == 1 && DelMode) {
            Operacionscr(1);
            AddorDel_OfflineDB(0);
            readFile(SPIFFS, "/IDs.txt");
          }

          AddMode = false;
          DelMode = false;
          Firebase_Buffer_Obtained = false;
          TimeRemaining = 0;
          parsed = 0;
        } 
      }
    }
    if (Firebase_Buffer_Obtained && !parsed) {
      initIDinFireBase(OfflineDB_Updater_buffer);
      UpdateIDFirebase(OfflineDB_Updater_buffer);
      if (AddMode)
        Modo_Agregar_ID_Timescr();
      if (DelMode)
        Modo_Eliminar_ID_Timescr();
      parsed = 1;
    }

    if (makeRecord > 0) {
      SetRecordFirebase(makeRecord);
      makeRecord = 0;
    }

    if (OneDaytimerFlag <= 0) {
      // do  daily sync
      if (!UpdateRecords() || !DeleteOldRecords())
        OneDaytimerFlag = 15;
      OneDaytimerFlag = 1440;
    }
  }
}*/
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
