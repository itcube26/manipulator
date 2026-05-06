void setup() {
  // put your setup code here, to run once:

}




#include <Vex5.h>

Vex5_Motor motor2;
Vex5_Motor motor7;
Vex5_Motor motor10;
Vex5_Motor motor3;


void setup() {
  Vex5.begin();
  motor12.begin(VEX5_PORT_2);
  motor4.begin(VEX5_PORT_7);
  motor6.begin(VEX5_PORT_10);
  motor5.begin(VEX5_PORT_3);
 

  Serial.begin(9600);
  Serial2.begin(115200); 
  Serial.println("Ready! Send F or 0");
}

// ------ перэд1 --------
void plecho_verh(){
  motor2.setSpeed(200);
}

void plecho_vniz(){
  motor2.setSpeed(-200);
}

void plecho_stop(){
  motor2.setSpeed(1);
} 
// --------------


// ------ перёд2 --------
void lokot_stop(){
  motor7.setSpeed(1);
}

void lokot_verh(){
 motor7.setSpeed(200);
}

void lokot_wniz(){
   motor7.setSpeed(-200);
}
// -----------лева право1--------------

void kist1_stop(){
  motor10.setSpeed(1);
}

void kist1_verh(){
 motor10.setSpeed(200);
}

void kist1_wniz(){
   motor10.setSpeed(-200);
}


// -----------лево право2--------------




void kist2_stop(){
  motor3.setSpeed(1);
}

void kist2_verh(){
 motor3.setSpeed(200);
}

void kist2_wniz(){
   motor3.setSpeed(-200);
}

void loop() {
  // put your main code here, to run repeatedly:
}