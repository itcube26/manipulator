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

void forward(){
 motor2.setSpeed(-200);
 motor7.setSpeed(200);
}

void backward(){
  motor2.setSpeed(200);
 motor7.setSpeed(-200);
}

void left(){
   motor3.setSpeed(200);
 motor10.setSpeed(-200);
}

void right(){
   motor3.setSpeed(-200);
 motor10.setSpeed(200);
}

void stop(){
  motor2.setSpeed(0);
 motor7.setSpeed(0);
 motor3.setSpeed(0);
 motor10.setSpeed(0);
}


void loop() {
  // Читаем из Serial (USB), а не Serial2
  if (Serial2.available()) {

    char a = Serial2.read();
    Serial.print("Received: ");
    Serial.println(a); // Покажет, что именно пришло

   

    switch(a){
      case 'F':
        plecho_verh();
        Serial.println("Motor UP");
        break;

      case 'B':
        plecho_vniz();
        Serial.println("Motor VNIZ");
        break;
       
      case 'T':
        lokot_verh();
        Serial.println("Motor UP");
        break;

      case 'X':
        lokot_wniz();
        Serial.println("Motor VNIZ");
        break;

      case 'A':
        mode = true;
        Serial.println("Manipulator ON");
        break;


      case 'P':
        mode = false;
        Serial.println("platform ON");
        break;

      case '0':
        plecho_stop();
        lokot_stop();
        kist2_stop();
        kist1_stop();
        Serial.println("Motor STOP");
        break;

      







       case 'C':
        kist1_verh();
        Serial.println("Motor UP");
        break;

      case 'S':
        kist1_wniz();
        Serial.println("Motor VNIZ");
        break;
      






case 'L':
        kist2_verh();
        Serial.println("Motor UP");
        break;

      case 'R':
        kist2_wniz();
        Serial.println("Motor VNIZ");
        break;








      default:
        Serial.println("Unknown command");
        break;

    }
  }
}