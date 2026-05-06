#include <Vex5.h>

Vex5_Motor motor12;

// ===== ФУНКЦИИ =========
void plecho_verh(){
  motor12.setSpeed(200);
}

void plecho_wniz(){
  motor12.setSpeed(-200);
}

void plecho_stop(){
  motor12.setSpeed(1);
}
// ========================

void setup() {

  Vex5.begin();
  motor12.begin(VEX5_PORT_12);

  Serial.begin(9600); // робот общается с компьютером (вывод на монитор порта)
  Serial2.begin(115200);  // получаем команды от bluetooth

}

void loop() {
  if (Serial2.available() > 0) { // если мы получили команду
    char a = Serial2.read(); // читаем символ из приложения
    Serial.println(a);  // выводим символ чтобы понять что это за символ
    executeCommand(a); // запускаем что-то по символу - F=вперед, B=назад
  }
}

void executeCommand(char command){
  switch(command){
    case 'F':
      plecho_verh();
      break;

    case '0':
      plecho_stop();
      break;
      
    case 'B':
      plecho_wniz();
      break;
  }
}