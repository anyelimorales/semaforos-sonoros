// Librerias y clases
#include <Arduino.h>
#include "Semaforo.h"
#include "SemaforoPeatonal.h"
#include "Boton.h"

// Instancias de semaforos vehiculares
Semaforo semaforoVehicular1(8, 9, 10);
Semaforo semaforoVehicular2(13, 12, 11);

// Instancias de semaforos peatonales
SemaforoPeatonal semaforoPeatonal1(17, 16);
SemaforoPeatonal semaforoPeatonal2(15, 14); 

// Instancias de botones
Boton boton1(A8, 50);
Boton boton2(A9, 50);

// Asignacion de pines a zumbadores
int buzzerX = A14;
int buzzerY = A15;

// Declaracion de variables
const int intervalo1 = 10000; // Duracion de fase 1 y 3
const int intervalo2 = 4000; // Duracion de fase 0 y 2
unsigned long tiempoInicio; // Inicio de una fase
unsigned long tiempoActual;
int faseActual;

void setup() {
  // Comunicacion entre placa y computadora
  Serial.begin(9600);
  tiempoInicio = millis();
}

void loop() {
  tiempoActual = millis();
  // Lectura de estado de botones
  boton1.leer();
  boton2.leer();
  
  // Boton1 solo se presiona en fase 3 y realiza la transicion a la siguiente fase
  if(boton1.presionado() && faseActual == 3){
    faseActual = 0;
    tiempoInicio = tiempoActual;
  }

  // Boton2 solo se presiona en fase 1 y realiza la transicion a la siguiente fase
  if(boton2.presionado() && faseActual == 1){
    faseActual = 2;
    tiempoInicio = tiempoActual;
  }

  // Control de fases
  switch(faseActual){
    case 0:
      semaforoVehicular1.encenderAmarillo();
      semaforoVehicular2.encenderRojo();
      semaforoPeatonal1.encenderRojo();
      semaforoPeatonal2.encenderRojo();
      
      // Zumbadores apagados
      noTone(buzzerX);
      noTone(buzzerY);
      
      // Duracion de 4 segundos
      if(tiempoActual - tiempoInicio >= intervalo2){
        faseActual = 1; // Cambio de fase 
        tiempoInicio = tiempoActual;
      }

      break;
    case 1:
      semaforoVehicular1.encenderRojo();
      semaforoVehicular2.encenderVerde();
      semaforoPeatonal1.encenderVerde();
      semaforoPeatonal2.encenderRojo();
      
      // Zumbador del eje X sonando 
      tone(buzzerX,100);
      noTone(buzzerY);
      
      // Duracion de 10 segundos
      if(tiempoActual - tiempoInicio >= intervalo1){
        faseActual = 2; // Cambio de fase
        tiempoInicio = tiempoActual;
      }

      break;
    case 2:
      semaforoVehicular1.encenderRojo();
      semaforoVehicular2.encenderAmarillo();
      semaforoPeatonal1.encenderRojo();
      semaforoPeatonal2.encenderRojo();
      
      // Zumbadores apagados
      noTone(buzzerX);
      noTone(buzzerY);
      
      // Duracion de 4 segundos
      if(tiempoActual - tiempoInicio >= intervalo2){
        faseActual = 3;
        tiempoInicio = tiempoActual;
      }

      break;
    case 3:
      semaforoVehicular1.encenderVerde();
      semaforoVehicular2.encenderRojo();
      semaforoPeatonal1.encenderRojo();
      semaforoPeatonal2.encenderVerde();
      
      // Zumbador del eje Y sonando
      noTone(buzzerX);
      tone(buzzerY,400);
      
      // Durancion de 10 segundos
      if(tiempoActual - tiempoInicio >= intervalo1){
        faseActual = 0; // Cambio de fase
        tiempoInicio = tiempoActual;
      }

      break;
  }
}
