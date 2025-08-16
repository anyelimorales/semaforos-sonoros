class Semaforo {
  private:
    int pinRojo, pinAmarillo, pinVerde;

  public:
    Semaforo(int rojo, int amarillo, int verde): pinRojo(rojo), pinAmarillo(amarillo), pinVerde(verde) {
      pinMode(pinRojo,OUTPUT);
      pinMode(pinAmarillo,OUTPUT);
      pinMode(pinVerde,OUTPUT);
    }

    void encenderRojo(){
      apagar();
      digitalWrite(pinRojo,HIGH);
    }

    void encenderAmarillo(){
      apagar();
      digitalWrite(pinAmarillo,HIGH);
    }

    void encenderVerde(){
      apagar();
      digitalWrite(pinVerde,HIGH);
    }

    void apagar(){
      digitalWrite(pinRojo,LOW);
      digitalWrite(pinAmarillo,LOW);
      digitalWrite(pinVerde,LOW);
    }
};
