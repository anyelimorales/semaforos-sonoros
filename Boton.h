class Boton {
  private:
    int pinBoton;
    bool estadoAnterior;
    unsigned long temporizador;
    unsigned long tiempoRebote;
    bool botonPresionado;

  public:
    Boton(int pin, unsigned long rebote): pinBoton(pin), estadoAnterior(LOW), temporizador(0), tiempoRebote(rebote), botonPresionado(false) {
      pinMode(pinBoton,INPUT_PULLUP);
    }

    bool leer(){
      int estadoActual = digitalRead(pinBoton);

      if(estadoActual != estadoAnterior){
        temporizador = millis();
      }

      if((millis() - temporizador) > tiempoRebote){
        if(estadoActual == HIGH && !botonPresionado){
          botonPresionado = true;
        } else if(estadoActual == LOW){
          botonPresionado = false;
        }
      }

      estadoAnterior = estadoActual;
    }

    bool presionado(){
      return botonPresionado;
    }
};
