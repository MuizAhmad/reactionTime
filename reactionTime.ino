const int BUTTON1 = 6;
const int BUTTON2 = 5;
const int WHITE1 = 12;
const int WHITE2 = 7;

const int COUNTDOWN_PINS[] = {8, 9, 10};  // red, yellow, green
const int BUZZER = 11;

const int SHIFT_REGISTER = 4;
const int STORAGE_REGISTER = 3;
const int SERIAL_DATA = 2;

const int DIGIT_PINS[] = {A5, A4, A3, A2};

// listing the segment patterns for the 7SD (0-9)
// e.g 0 has segments a, b, c, d, e, f
// order of segments is Q7 -> Q0 but Q0 is unused
const byte DIGITS[] = {
  0b01111110, 0b00001100, 0b10110110, 0b10011110, 0b11001100,
  0b11011010, 0b11111010, 0b00001110, 0b11111110, 0b11011110
};

// determines every state the game can be in
enum GameStates {
  WAITING,
  COUNTDOWN,
  ANTICIPATION,
  LIGHT_UP,
  GAME_END
};

GameStates state = WAITING;
// used to measure and display reaction time
unsigned long startTime;
unsigned int reactionTime;

// checks if a button is pressed
bool buttonPressed() {
  return digitalRead(BUTTON1) == LOW || digitalRead(BUTTON2) == LOW;
}

// active buzzer makes its own tone, so just switch it on and off
void beep() {
  digitalWrite(BUZZER, HIGH);
  delay(200);
  digitalWrite(BUZZER, LOW);
}

// uses multiplexing to show the number on the 4D7SD
void showNumber(unsigned int value) {
  for (int i = 3; i >= 0; i--) {
    digitalWrite(STORAGE_REGISTER, LOW);
    shiftOut(SERIAL_DATA, SHIFT_REGISTER, MSBFIRST, DIGITS[value % 10]);
    digitalWrite(STORAGE_REGISTER, HIGH);

    digitalWrite(DIGIT_PINS[i], LOW);
    delay(2);
    digitalWrite(DIGIT_PINS[i], HIGH);

    value /= 10;
    if (value == 0) break;
  }
}

// shows number for a set duration
void showFor(unsigned int value, unsigned long duration) {
  unsigned long begin = millis();
  while (millis() - begin < duration) {
    showNumber(value);
  }
}

void setup() {
  pinMode(BUTTON1, INPUT_PULLUP);
  pinMode(BUTTON2, INPUT_PULLUP);
  pinMode(WHITE1, OUTPUT);
  pinMode(WHITE2, OUTPUT);
  for(int i = 0; i < 3; i++) {
    pinMode(COUNTDOWN_PINS[i], OUTPUT);
  }
  pinMode(BUZZER, OUTPUT);
  pinMode(SHIFT_REGISTER, OUTPUT);
  pinMode(STORAGE_REGISTER, OUTPUT);
  pinMode(SERIAL_DATA, OUTPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(DIGIT_PINS[i], OUTPUT);
    digitalWrite(DIGIT_PINS[i], HIGH);
  }
  // reads random noise from A0 for better randomness
  randomSeed(analogRead(A0));
}

// the loop function just switches between each game state
void loop() {
  switch(state) {
    case WAITING:
      // clicking a button starts the game
      if (buttonPressed()) {
        state = COUNTDOWN;
      }
      break;
    case COUNTDOWN:
      digitalWrite(WHITE1, LOW);
      digitalWrite(WHITE2, LOW);
      for(int i = 0; i < 3; i++) {
        digitalWrite(COUNTDOWN_PINS[i], HIGH);
        beep();       // 200 ms
        delay(600);   // LED stays on for 800 ms in total
        digitalWrite(COUNTDOWN_PINS[i], LOW);
        delay(800);
      }
      delay(700); // 1.5 seconds after the countdown felt smooth
      state = ANTICIPATION;
      break;
    case ANTICIPATION: {
      unsigned long waitTime = random(0, 5001);
      unsigned long waitStart = millis();
      bool falseStart = false;

      // checking false starts to prevent cheating
      do {
        if (buttonPressed()) {
          falseStart = true;
          break;
        }
      } while (millis() - waitStart < waitTime);

      // restart the game if false start is true
      // else light up the white LEDs 
      if (falseStart) {
        state = COUNTDOWN;
      } else {
        digitalWrite(WHITE1, HIGH);
        digitalWrite(WHITE2, HIGH);
        startTime = millis();
        state = LIGHT_UP;
      }
      break;
    }
    case LIGHT_UP:
      if (digitalRead(BUTTON1) == LOW) {
        // caps reaction time at 9.999 seconds
        // avg reaction time is less than 300 ms so this isnt a concern
        reactionTime = min(millis() - startTime, 9999UL);
        // turns loser's LED off
        digitalWrite(WHITE2, LOW);
        // buzzer to announce winner
        beep();
        state = GAME_END;
      }
      else if (digitalRead(BUTTON2) == LOW) {
        reactionTime = min(millis() - startTime, 9999UL);
        digitalWrite(WHITE1, LOW);
        beep();
        state = GAME_END;
      }
      break;
    case GAME_END:
      // flashes reaction time on 4D7S
      for (int i = 0; i < 2; i++) {
        showFor(reactionTime, 400);
        delay(600);
      }
      // if winner is still pressing the button from before
      while (buttonPressed()) {
        showNumber(reactionTime);
      }
      showFor(reactionTime, 50); // ignores contact bounce on button release
      
      while (!buttonPressed()) {
        showNumber(reactionTime);
      }
      // if button is pressed, breaks out of while loop and starts new game
      state = COUNTDOWN;
      break;
  }
}