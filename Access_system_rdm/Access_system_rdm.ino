#include "headers.h"
#include "bitmaps.h"
#include "definitions.h"

void setup() {   //SETUP---------------------------------------------------------------------------------
  Serial.begin(9600);
  pinMode(ISR_PINJ2, INPUT);
  attachInterrupt(ISR_PINJ2, rdmISR, RISING);
  pinMode(BUTTON_PIN, INPUT);
  attachInterrupt(BUTTON_PIN, buttonisr,  RISING);
  pinMode(BUZZER_PIN, OUTPUT);
  ssrfid.begin(9600);
  ssrfid.listen();
  if (!SD.begin()) {
    Serial.println("Card Mount Failed");
    Error_found(-101);
  }
  if (SD.cardType() == CARD_NONE) {
    Serial.println("No SD card attached");
    Error_found(-103);
  }
  IDdatabase = SD.open("/IDs.txt", FILE_READ, "ANSI");
  if (!IDdatabase) {
    Serial.println("Failed to open data.txt");
    Error_found(-102);
  }
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    Error_found(-104);
  }
  // Clear the buffer.
  display.clearDisplay();
  display.setRotation(0);
}

void loop() { //LOOP-----------------------------------------------------------------------------------------------------------
  def_scr();
  if (rdm_isr_trigger) {
    //tone(15, 1200, 175);
    IDextracter ();
    IDs_in_database();
    for (int i = 0; i < 8; i++) {
      Serial.print(reading_buffer[i + 2]);
    }
    Serial.print(existentIDs);
    Serial.print(FindID(0, existentIDs));
    if (FindID(0, existentIDs) > 0) {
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
//    Serial.print(existentIDs);
//    Serial.print(FindID(0, existentIDs));
//    if (FindID(0, existentIDs) > 0) {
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

*/
