#include "C:\Users\caser\Documents\GitHub\Access-system-rdm\Access_system_rdm\headers.h"

void setup() {  //SETUP---------------------------------------------------------------------------------
  Serial.begin(115200);

  pinMode(ISR_PINJ2, INPUT);
  attachInterrupt(ISR_PINJ2, rdmISR, RISING);
  pinMode(BUTTON_PIN1, INPUT);
  pinMode(BUTTON_PIN2, INPUT);
  attachInterrupt(BUTTON_PIN1, button1isr, RISING);  //to be - damper
  attachInterrupt(BUTTON_PIN2, button2isr, RISING);  //to be - updater
  delay(100);
  pinMode(BUZZER_PIN, OUTPUT);
  ssrfid.begin(9600);
  ssrfid.listen();

  if (!SPIFFS.begin(FORMAT_SPIFFS_IF_FAILED)) {
    Serial.println("SPIFFS Mount Failed");
    return;
  }
  //debug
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

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    IsError(-101);
  }
  // Clear the display buffer.
  display.clearDisplay();
  display.setRotation(0);
  // Connect to Wi-Fi
  Serial.print("Connecting to ");
  Serial.println("WIFI_SSID");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected.");
  delay(100);
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  getTime();
  getLocalTime();
}

void loop() {  //LOOP-----------------------------------------------------------------------------------------------------------
  if (button_trig1) {
    //Serial.println(AddorDel_OfflineDB(0));
    button_trig1 = false;
  }
  if (button_trig2) {
    //Serial.println(AddorDel_OfflineDB(1));
    button_trig2 = false;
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
}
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
