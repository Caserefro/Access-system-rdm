#ifndef headers.h
#define headers_h
/*
  ACCESS SYSTEM, TECNM ITV CPA 2023.
*/
void def_scr() {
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

void IRAM_ATTR buttonisr() {
  button_time = millis();
  if (button_time - last_button_time > 250) {
    button_trig = !button_trig;
    last_button_time = button_time;
    if (button_trig)
      FB_Add_sync++;
  }
}

void Error_found(int error_code) {
  for (;;) {
    Serial.print("Error code:"); Serial.print(error_code);
    Serial.print("Reinicie el equipo, y cheque la documentacion para mas informacion.");
    delay(5000);//agregar pantalla de error en UI.
  }
}

/*
  Documentation not yet written, therefore here's  a brief explanation of how error codes are supposed to work.
  -1 to -100 are reserved for program errors
  -101 to -200 are for Hardware problems
  -400 to -500 are for web/red error
*/

void  IDextracter() {
  buffer_index = 0;
  for (;;) {
    int ssvalue = ssrfid.read();
    if (ssvalue == -1) {
      continue;
    }

    reading_buffer[buffer_index++] = ssvalue;

    if (ssvalue == END_DATA) {
      rdm_isr_trigger = false;
      buffer_index = 0;
      return;
    }
  }
}

//ALL SD RELATED, FINDING/ADDING/REGISTERS*---------------------------
void IDs_in_database() {
  existentIDs = 0;
  if (!IDdatabase) {
    Serial.println("Failed to open data.txt");
    return;
  }
  existentIDs = IDdatabase.size() / 8;
}
int resultado_comparacion (int SD_searching_index) {
  IDdatabase.seek(SD_searching_index * 8);
  int coincidencias = 0;
  byte IDSD [8];
  // read data
  for (int i = 0; i < 8 ; i++, coincidencias++) {
    IDSD[i] = IDdatabase.read();
    if (IDSD[i] != reading_buffer[i + 2]) {
      if (IDSD[i] > reading_buffer[i + 2]) {
        return 2; //tarjeta a leer menor que el valor del idx en SD actual
      } else {
        return 3; //tarjeta a leer mayor que el valor del idx en SD actual
      }
      break; //could be return
    }
  }
  if (coincidencias == 8) {
    return 1; //bingo cabrones
  }
  return -1;
}

int FindID(int startSDidxval, int endSDidxval) {
  if (startSDidxval > endSDidxval) {
    return -1; //not found
  }
  int middle = (startSDidxval + endSDidxval) / 2;
  if (resultado_comparacion(middle) == 1) {
    return middle;
  }
  if (resultado_comparacion(middle) == 2) {
    return FindID(startSDidxval, middle - 1);
  }
  if (resultado_comparacion(middle) == 3) {
    return FindID(middle + 1, endSDidxval);
  }
  //return -1;
}

int AddID() {
  int newtotalcards;
  int overflowFix;
  IDdatabase = SD.open("/IDs.txt", FILE_READ, "UTF-8");
  if (!IDdatabase) {
    Serial.println("Failed to open data.txt");
    Error_found(-102);
  }
  IDs_in_database();
  newtotalcards = existentIDs + 1 ;
  int sortingarray[newtotalcards] ;
  for (int i = 0; i < newtotalcards; i++) {
    sortingarray[i] = i;
  }
  for (int i = 0, comparacion = 0; i < existentIDs; i++) {
    comparacion = resultado_comparacion(i);
    if (comparacion == 1) {
      Serial.println("This is an error message bc the card is already in the system");
      return -1;
    }
    if (comparacion == 3) {
      continue;
    }
    if (comparacion == 2) {
      for (int j = i; j < existentIDs;  j++) {
        sortingarray[j]++;
        sortingarray[existentIDs]--;
      }
      break;
    }
  }
  int strange_value = sortingarray[existentIDs];
  char ordered_ID_buffer[100];
  int current_position = 0;
  int last_writing_position = 0;
  // SD.remove("/ID_copy.txt");
  IDdatabase.seek(current_position);
  for (int gen = 0, spec = 0; gen < existentIDs + 1; gen++, spec++) {
    Serial.println(gen);
    Serial.println(spec);
    if (spec == 10) {
      current_position = IDdatabase.position();
      int num_elements = (last_writing_position < 99) ? (100 - last_writing_position - 1) : 0;
      memset(&ordered_ID_buffer[last_writing_position + 1], 0, num_elements * sizeof(char));

      IDdatabase.close();
      IDdatabase_copy = SD.open("/ID_copy.txt", FILE_APPEND, "ANSI");
      IDdatabase_copy.print(String(ordered_ID_buffer));
      IDdatabase_copy.close();

      IDdatabase = SD.open("/IDs.txt", FILE_READ, "ANSI");
      if (!IDdatabase) {
        Serial.println("Failed to open data.txt");
        Error_found(-102);
      }

      memset(ordered_ID_buffer, 0, sizeof(ordered_ID_buffer));
      spec = 0;
      IDdatabase.seek(current_position);
      Serial.println(current_position);
    }
    for (int i = 0; i < 8 && gen != strange_value ; i++) {
      ordered_ID_buffer[(spec * 8) + i] = IDdatabase.read();
      last_writing_position = (spec * 8) + i;
    }
    for (int i = 0; i < 8 && gen == strange_value ; i++) {
      ordered_ID_buffer[(spec * 8) + i] = reading_buffer[i + 2];
      last_writing_position = (spec * 8) + i;
    }
  }

  IDdatabase.close();
  Serial.println(String(ordered_ID_buffer));
  int num_elements = (last_writing_position < 99) ? (100 - last_writing_position - 1) : 0;
  memset(&ordered_ID_buffer[last_writing_position + 1], 0, num_elements * sizeof(char));
  IDdatabase_copy = SD.open("/ID_copy.txt", FILE_APPEND, "ANSI");
  IDdatabase_copy.print(String(ordered_ID_buffer));
  IDdatabase_copy.close();
  SD.remove("/IDs.txt");
  SD.rename("/ID_copy.txt", "/IDs.txt");
}

int EraseID() {
  int newtotalcards;
  int jumper;
  IDdatabase = SD.open("/IDs.txt", FILE_READ, "UTF-8");
  if (!IDdatabase) {
    Serial.println("Failed to open data.txt");
    return -1;
  }
  IDs_in_database();
  int strange_value = FindID(0, existentIDs); // add values to make function work
  if (strange_value == -1) {
    Serial.println("This is an error message bc the card is NOT in the system");
    return -1;
  }
  Serial.println(existentIDs);
  Serial.println(strange_value);
  char ordered_ID_buffer[100];
  int current_position = 0;
  int last_writing_position = 0;
  // SD.remove("/ID_copy.txt");
  IDdatabase.seek(0);
  for (int gen = 0, spec = 0; gen < existentIDs; gen++, spec++) {
    Serial.println(gen);
    Serial.println(spec);
    if (spec == 10) {
      jumper = 0;
      Serial.println(String(ordered_ID_buffer));
      current_position = IDdatabase.position();
      int num_elements = (last_writing_position < 99) ? (100 - last_writing_position - 1) : 0;
      memset(&ordered_ID_buffer[last_writing_position + 1], 0, num_elements * sizeof(char));

      IDdatabase.close();
      IDdatabase_copy = SD.open("/ID_copy.txt", FILE_APPEND, "ANSI");
      Serial.println(String(ordered_ID_buffer));
      IDdatabase_copy.print(String(ordered_ID_buffer));
      IDdatabase_copy.close();

      IDdatabase = SD.open("/IDs.txt", FILE_READ, "ANSI");
      if (!IDdatabase) {
        Serial.println("Failed to open data.txt");
        return -1;
      }

      memset(ordered_ID_buffer, 0, sizeof(ordered_ID_buffer));
      spec = 0;
      IDdatabase.seek(current_position);
      Serial.println(current_position);
    }
    if (gen == strange_value) {
      jumper = -8;
      for (int i = 0; i < 8; i++) {
        IDdatabase.read();
        last_writing_position = (spec * 8) + i;
        Serial.println(last_writing_position);
        Serial.println("**************-*--*-*----------------**********");
      }
    }
    if (gen != strange_value) {
      for (int i = 0; i < 8 && gen != strange_value; i++) {
        ordered_ID_buffer[((spec * 8) + i) + jumper] = IDdatabase.read();
        last_writing_position = (spec * 8) + i;
        Serial.println(last_writing_position);
        for (byte j = 0; j < 100; j++) {
          Serial.print(String(ordered_ID_buffer[j]));
        }
        Serial.println();
        Serial.println(String(ordered_ID_buffer));
      }
    }
  }
  IDdatabase.close();
  Serial.println(String(ordered_ID_buffer));
  int num_elements = (last_writing_position < 99) ? (100 - last_writing_position - 1) : 0;
  memset(&ordered_ID_buffer[last_writing_position + 1], 0, num_elements * sizeof(char));
  IDdatabase_copy = SD.open("/ID_copy.txt", FILE_APPEND, "ANSI");
  IDdatabase_copy.print(String(ordered_ID_buffer));
  IDdatabase_copy.close();
  SD.remove("/IDs.txt");
  SD.rename("/ID_copy.txt", "/IDs.txt");
  return 1;
}

#endif