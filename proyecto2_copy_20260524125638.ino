#include <Servo.h>
void cero();
void uno();
void dos();

//led display
const int LED = 2;
const int LED2 = 3;
const int LED3 = 4;
//const int LED4 = ; NO LO ESTAMOS USANDO
const int LED5 = 5;
const int LED6 = 6;
const int LED7 = 7;
const int LED8 = 8; 

//rgb
const int rojo = 10;
const int verde = 11;
const int azul = 9;

//servo
Servo motor;
int servo = A2;
const int potenciometro = A3;
//latidos
int valor = 0;
int lpm = 0;
int grados = 0;

//temp
int valor2 = 0;
int temp = 0;
int grados2 = 0;
const int buz = A4;


int boton = A0;
int boton2 = A5;

int num = 0;
int num2 = 0;

int salida, salida2;




void setup() {
  pinMode(LED, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
//pinMode(LED4, OUTPUT);
  pinMode(LED5, OUTPUT);
  pinMode(LED6, OUTPUT);
  pinMode(LED7, OUTPUT);
  pinMode(LED8, OUTPUT);
  pinMode(buz, OUTPUT);
  pinMode(boton, INPUT);
  pinMode(boton2, INPUT);

  pinMode(rojo, OUTPUT);
  pinMode(verde, OUTPUT);
  pinMode(azul, OUTPUT);

  motor.attach(servo);

 

  Serial.begin(9600);

}

void loop() {
  //boton1
   int estado = digitalRead(boton);
  delay(15);
  if (estado == HIGH){
    (salida = 1);

  }
  if(salida == 1 && estado == LOW){
    salida = 0;
    num++;
     if(num > 2) 
  num = 0;
  }
      
  //boton2
  int estado2 = digitalRead(boton2);
  delay(10);
  if (estado2 == HIGH){
    (salida2 = 1);
  }
  if(salida2 == 1 && estado2 == LOW){
    salida2 = 0;
    num2++;
     if(num2 > 1) 
  num2 = 0;
     
  }


  switch(num){
    //todo apagado, contador 0
    case 0:
    //0 display
    cero();


    digitalWrite(rojo,LOW);
    digitalWrite(verde,LOW);
    digitalWrite(azul,LOW);

    digitalWrite(buz,LOW);

    motor.write(180);

    



    break;

    //Monitor de Frecuencia Cardíaca, contador 1
    case 1:
    //1 display
    uno();

    valor = analogRead(potenciometro);
    lpm = map(valor, 0, 1023, 0, 200);
    grados = map(lpm, 0, 200, 0, 180);

    motor.write(grados);

    if (lpm < 60) {
      digitalWrite(rojo,HIGH);
      digitalWrite(verde,HIGH);
      digitalWrite(azul,LOW);
    }

    if (lpm >= 60 && lpm <= 100) {
      digitalWrite(rojo,LOW);
      digitalWrite(verde,HIGH);
      digitalWrite(azul,LOW);
    }

    if (lpm > 100 && lpm <= 150) {
      digitalWrite(rojo,HIGH);
      digitalWrite(verde,LOW);
      digitalWrite(azul,LOW);
    }

    if (lpm > 150) {
      digitalWrite(rojo,HIGH);
      digitalWrite(verde,LOW);
      digitalWrite(azul,LOW);
      delay(200);
      digitalWrite(rojo,LOW);
      delay(200);
    }
    
    break;

    //Monitor de Temperatura Corporal, contador 2
    case 2:
    //2 display
    dos();

    valor2 = analogRead(potenciometro);
    temp = map(valor2, 0, 1023, 20, 45);
    Serial.println(valor2);
    Serial.println(temp);
    Serial.println("------");
   
    //Hipotermia
    if (temp >= 20 && temp <= 35) {
      digitalWrite(rojo,HIGH);
      digitalWrite(verde,LOW);
      digitalWrite(azul,HIGH);
      motor.write(0);
      
      if (num2 == 0) {
          digitalWrite(buz, HIGH);
        } else {
          digitalWrite(buz, LOW);
        }

    }

   //Normal
    if (temp > 35 && temp <= 37) {
      digitalWrite(rojo,LOW);
      digitalWrite(verde,HIGH);
      digitalWrite(azul,HIGH);
      digitalWrite(buz, LOW);
      num2 = 0;
      motor.write(45);
    }

    //Febrícula
    if (temp > 37  && temp <= 38 ) {
      digitalWrite(rojo,HIGH);
      digitalWrite(verde,HIGH);
      digitalWrite(azul,LOW);
      digitalWrite(buz, LOW);
      num2 = 0;
      motor.write(90);
    }

    //Fiebre
    if (temp > 38 && temp <= 39 ) {
      analogWrite(rojo, 255);   
      analogWrite(verde, 165); 
      analogWrite(azul, 0);
      digitalWrite(buz, LOW);
      num2 = 0;
      motor.write(135);
    }

    //Fiebre alta
    if (temp > 39) {
      digitalWrite(rojo,HIGH);
      digitalWrite(verde,HIGH);
      digitalWrite(azul,HIGH);
      motor.write(180);
      
       if (num2 == 0) {
          digitalWrite(buz, HIGH);
        } else {
          digitalWrite(buz, LOW);
        }


    }
    
    break;


  }   

}

void cero(){
    digitalWrite(LED,HIGH);
    digitalWrite(LED2,HIGH);
    digitalWrite(LED3,HIGH);
  //digitalWrite(LED4,  );
    digitalWrite(LED5,HIGH);
    digitalWrite(LED6,HIGH);
    digitalWrite(LED7,HIGH);
    digitalWrite(LED8,LOW);

  
}

void uno(){
    digitalWrite(LED5,HIGH);
    digitalWrite(LED3,HIGH);
  //digitalWrite(LED4,  );
    digitalWrite(LED,LOW);
    digitalWrite(LED2,LOW);
    digitalWrite(LED6,LOW);
    digitalWrite(LED7,LOW);
    digitalWrite(LED8,LOW);


  
}

void dos(){
  	digitalWrite(LED6,HIGH);
    digitalWrite(LED5,HIGH);
    digitalWrite(LED8,HIGH);
    digitalWrite(LED,HIGH);
    digitalWrite(LED2,HIGH);
    digitalWrite(LED3, LOW);
    digitalWrite(LED7,LOW);
  //digitalWrite(LED4,  );
  
}
