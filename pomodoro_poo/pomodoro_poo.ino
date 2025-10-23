// Pomodoro Timer com classe Led (POO)

// ----------------------
// Classe Led
// ----------------------
class Led {
  private:
    int pin;
    bool state;

  public:
    // Construtor
    Led(int p) : pin(p), state(false) {}

    // Inicializa o pino
    void begin() {
      pinMode(pin, OUTPUT);
      off();
    }

    // Liga o LED
    void on() {
      digitalWrite(pin, HIGH);
      state = true;
    }

    // Desliga o LED
    void off() {
      digitalWrite(pin, LOW);
      state = false;
    }

    // Alterna o estado
    void toggle() {
      state ? off() : on();
    }

    // Retorna o estado atual
    bool isOn() {
      return state;
    }
};

// ----------------------
// Classe Pomodoro
// ----------------------
class Pomodoro {
  private:
    unsigned long TASK_TIME;
    unsigned long BREAK_TIME;
    unsigned long startTime;
    bool isTaskPhase;
    bool isRunning;

    Led &taskLed;   // referência a um objeto Led
    Led &breakLed;  // referência a outro objeto Led

  public:
    // Construtor
    Pomodoro(Led &task, Led &brk, unsigned long taskTime, unsigned long breakTime)
      : taskLed(task), breakLed(brk),
        TASK_TIME(taskTime), BREAK_TIME(breakTime),
        startTime(0), isTaskPhase(true), isRunning(false) {}

    void begin() {
      taskLed.begin();
      breakLed.begin();
    }

    void start() {
      if (!isRunning) {
        isRunning = true;
        startTime = millis();
        isTaskPhase = true;
        taskLed.on();
        breakLed.off();
        Serial.println("Nova tarefa iniciada. Foque no trabalho!");
      }
    }

    void update() {
      if (!isRunning) return;

      unsigned long currentTime = millis();

      if (isTaskPhase && (currentTime - startTime >= TASK_TIME)) {
        // Troca para pausa
        isTaskPhase = false;
        startTime = currentTime;
        taskLed.off();
        breakLed.on();
        Serial.println("Tempo de trabalho concluído. Faça uma pausa!");
      }

      else if (!isTaskPhase && (currentTime - startTime >= BREAK_TIME)) {
        // Troca para novo ciclo de trabalho
        isTaskPhase = true;
        startTime = currentTime;
        breakLed.off();
        taskLed.on();
        Serial.println("Pausa encerrada. Hora de voltar ao trabalho!");
      }
    }

    void stop() {
      isRunning = false;
      taskLed.off();
      breakLed.off();
      Serial.println("Pomodoro encerrado.");
    }
};

// ----------------------
// Instancia os LEDs e o Pomodoro
// ----------------------
Led taskLed(13);
Led breakLed(12);
Pomodoro pomodoro(taskLed, breakLed, 10000, 5000); // 10s de trabalho, 5s de pausa

void setup() {
  Serial.begin(9600);
  pomodoro.begin();
  pomodoro.start(); // começa automaticamente
}

void loop() {
  pomodoro.update();
}