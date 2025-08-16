class SemaforoPeatonal {
  private:
    int pinRojo, pinVerde;

  public:
    SemaforoPeatonal(int rojo, int verde): pinRojo(rojo), pinVerde(verde) {
      pinMode(pinRojo,OUTPUT);
      pinMode(pinVerde,OUTPUT);
    }

    void encenderRojo(){
      digitalWrite(pinVerde,LOW);
      digitalWrite(pinRojo,HIGH);
    }

    void encenderVerde(){
      digitalWrite(pinVerde,HIGH);
      digitalWrite(pinRojo,LOW);
    }
};
