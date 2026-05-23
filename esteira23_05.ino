#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

class Led {
  private:
    int pino;

  public:
    Led(int pin) {
      pino = pin;
      pinMode(pino, OUTPUT);
    }

    void ligar() {
      digitalWrite(pino, HIGH);
    }

    void desligar() {
      digitalWrite(pino, LOW);
    }
};

class Motor {
  private:
    int pino;
  public:
    Motor(int pin) {
      pino = pin;
      pinMode(pino, OUTPUT);
    }
    void ligar() {
      digitalWrite(pino, HIGH);
    }
    void desligar() {
      digitalWrite(pino, LOW);
    }
};

class Sensor {
  protected:
    int pino;
  public:
    Sensor(int pin) {
      pino = pin;
      pinMode(pino, INPUT);
    }
};

class SensorIndutivo : public Sensor {
  public:
    SensorIndutivo(int pin) : Sensor(pin) {}
    bool detectarMetal() {
      return digitalRead(pino);
    }
};

class SensorCapacitivo : public Sensor {
  public:
    SensorCapacitivo(int pin) : Sensor(pin) {}
    bool detectarObjeto() {
      return digitalRead(pino);
    }
};

class Buzzer {
  private:
    int pino;
  public:
    Buzzer(int pin) {
      pino = pin;
      pinMode(pino, OUTPUT);
    }
    void apitar() {
      digitalWrite(pino, HIGH);
      delay(200);
      digitalWrite(pino, LOW);
    }
};

class Desviador {
  private:
    Led esquerda;
    Led direita;
  public:
    Desviador(int esq, int dir)
      : esquerda(esq), direita(dir) {}
    void moverEsquerda() {
      esquerda.ligar();
      direita.desligar();
    }
    void moverDireita() {
      direita.ligar();
      esquerda.desligar();
    }
    void parar() {
      esquerda.desligar();
      direita.desligar();
    }
};

// =====================================================
// ESTEIRA

class Esteira {
  private:
    Motor motor;
    SensorIndutivo sensorInd;
    SensorCapacitivo sensorCap;
    Desviador desviador;
    Buzzer buzzer;
    Led ledSistema;

  public:
    Esteira(
      int pinMotor,
      int pinInd,
      int pinCap,
      int ledEsq,
      int ledDir,
      int pinBuzzer,
      int pinLedSistema
    )
    : motor(pinMotor),
      sensorInd(pinInd),
      sensorCap(pinCap),
      desviador(ledEsq, ledDir),
      buzzer(pinBuzzer),
      ledSistema(pinLedSistema)
    {
    }
    void iniciar() {
      lcd.begin(16,2);
      lcd.print("ESTEIRA");
      lcd.setCursor(0,1);
      lcd.print("INICIANDO");
      ledSistema.ligar();
      motor.ligar();
      delay(2000);
      lcd.clear();
    }
    void executar() {
      // METAL
      if(sensorInd.detectarMetal()) {
        lcd.clear();
        lcd.print("METAL");
        lcd.setCursor(0,1);
        lcd.print("ESQUERDA");
        desviador.moverEsquerda();
        buzzer.apitar();
        delay(2000);
        desviador.parar();
      }
      // PLASTICO / PAPEL
      else if(sensorCap.detectarObjeto()) {
        lcd.clear();
        lcd.print("PLASTICO");
        lcd.setCursor(0,1);
        lcd.print("DIREITA");
        desviador.moverDireita();
        buzzer.apitar();
        delay(2000);
        desviador.parar();
      }
      // NADA DETECTADO
      else {
        lcd.clear();
        lcd.print("AGUARDANDO...");
        desviador.parar();
      }
    }
};

// OBJETO PRINCIPAL
Esteira esteira(
  6,   // motor
  7,   // sensor indutivo
  8,   // sensor capacitivo
  9,   // led esquerda
  10,  // led direita
  13,  // buzzer
  A0   // led sistema
);

// SETUP
void setup() {
  esteira.iniciar();
}

// LOOP
void loop() {
  esteira.executar();
  delay(200);
}