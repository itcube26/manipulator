#include <Vex5.h>

Vex5_Motor motor12;
Vex5_Motor motor4;
Vex5_Motor motor6;
Vex5_Motor motor5;
Vex5_Motor motor2;
Vex5_Motor motor7;
Vex5_Motor motor3;
Vex5_Motor motor10;

bool mode = true; // true - манипулятор, false - платформа

int16_t goalSpeed = 200;


void setup() {
  Vex5.begin();
  motor12.begin(VEX5_PORT_12);
  motor4.begin(VEX5_PORT_4);
  motor6.begin(VEX5_PORT_6);
  motor5.begin(VEX5_PORT_5);
  motor2.begin(VEX5_PORT_2);
  motor7.begin(VEX5_PORT_7);
  motor3.begin(VEX5_PORT_3);
  motor10.begin(VEX5_PORT_10);

  Serial.begin(9600);
  Serial2.begin(115200); 
  Serial.println("Ready! Send F or 0");

}

// ------ ПЛЕЧО --------
void plecho_verh(){
  motor12.setSpeed(200);
}

void plecho_vniz(){
  motor12.setSpeed(-200);
}

void plecho_stop(){
  motor12.setSpeed(1);
} 
// --------------


// ------ локоть --------
void lokot_stop(){
  motor4.setSpeed(1);
}

void lokot_verh(){
 motor4.setSpeed(200);
}

void lokot_wniz(){
   motor4.setSpeed(-200);
}
// -----------поворот кисти--------------

void kist1_stop(){
  motor6.setSpeed(1);
}

void kist1_verh(){
 motor6.setSpeed(200);
}

void kist1_wniz(){
   motor6.setSpeed(-200);
}


// -----------кисть--------------




void kist2_stop(){
  motor5.setSpeed(1);
}

void kist2_verh(){
 motor5.setSpeed(200);
}

void kist2_wniz(){
   motor5.setSpeed(-200);
}


// ДВИЖЕНИЕ ПО ПОЛЮ

void rotateLeft(){
  motor2.setSpeed(-goalSpeed);
  motor7.setSpeed(-goalSpeed);
}


void rotateride(){
  motor2.setSpeed(goalSpeed);
  motor7.setSpeed(goalSpeed);
}

void forward(){
 motor2.setSpeed(-goalSpeed);

 motor7.setSpeed(goalSpeed);
}

void backward(){
  motor2.setSpeed(goalSpeed);
 motor7.setSpeed(-goalSpeed);
}

void left(){
   motor3.setSpeed(goalSpeed);
 motor10.setSpeed(-goalSpeed);
}

void right(){
   motor3.setSpeed(-goalSpeed);
 motor10.setSpeed(goalSpeed);
}

void stop(){
  motor2.setSpeed(0);
 motor7.setSpeed(0);
 motor3.setSpeed(0);
 motor10.setSpeed(0);
}


void loop() {
  if (Serial2.available()) {
    char a = Serial2.read();
    Serial.print("Received: ");
    Serial.println(a);

    // === Кнопки переключения режима (работают всегда) ===
    if (a == 'A') {
      mode = true;
      Serial.println(">>> Mode: MANIPULATOR");
      stop();           // Останавливаем платформу при переключении
      plecho_stop(); lokot_stop(); kist1_stop(); kist2_stop(); // и манипулятор
      return;
    }
    if (a == 'P') {
      mode = false;
      Serial.println(">>> Mode: PLATFORM");
      stop();
      plecho_stop(); lokot_stop(); kist1_stop(); kist2_stop();
      return;
    }

   

    if (a == '1') {
      goalSpeed = 600;
      return;
    }
    if (a == '2') {
      goalSpeed = 900;
      return;
    }

if (a == '3') {
      goalSpeed = 1200;
      return;
    }

if (a == '4') {
      goalSpeed = 1500;
      return;
    }
if (a == '5') {
      goalSpeed = 1800;
      return;
    }

if (a == '6') {
      goalSpeed = 2100;
      return;
    }

if (a == '7') {
      goalSpeed = 2400;
      return;
    }





if (a == '8') {
      goalSpeed = 2700;
      return;
    }
if (a == '9') {
      goalSpeed = 3000;
      return;
    }





    // === Обработка команд в зависимости от режима ===
    if (mode) {
      // 🔧 РЕЖИМ МАНИПУЛЯТОРА
      switch(a) {
        case 'F': plecho_verh(); Serial.println("Plecho UP"); break;
        case 'B': plecho_vniz(); Serial.println("Plecho DN"); break;
        case 'T': lokot_verh();  Serial.println("Lokot UP"); break;
        case 'X': lokot_wniz();  Serial.println("Lokot DN"); break;
        case 'C': kist1_verh();  Serial.println("Kist1 UP"); break;
        case 'S': kist1_wniz();  Serial.println("Kist1 DN"); break;
        case 'L': kist2_verh();  Serial.println("Kist2 UP"); break;
        case 'R': kist2_wniz();  Serial.println("Kist2 DN"); break;
        case '0': 
          plecho_stop(); lokot_stop(); kist1_stop(); kist2_stop(); 
          Serial.println("All motors STOP"); 
          break;
        default: Serial.println("Unknown manipulator command"); break;
      }
    } 
    else {
      // 🚗 РЕЖИМ ПЛАТФОРМЫ
      switch(a) {
         case 'C': rotateride();  Serial.println("rotateride"); break;
        case 'S': rotateLeft();  Serial.println("rotateLeft"); break;
        case 'F': forward();  Serial.println("Forward"); break;
        case 'B': backward(); Serial.println("Backward"); break;
        case 'L': left();     Serial.println("Left"); break;
        case 'R': right();    Serial.println("Right"); break;
        case '0': stop();     Serial.println("Platform STOP"); break;
        default: Serial.println("Unknown platform command"); break;
      }
    }
  }
}