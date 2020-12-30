
//--------------- DISPLAY libraries ---------------
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


//--------------- DISPLAY ---------------
#define SCREEN_WIDTH 128                  // OLED display width, in pixels
#define SCREEN_HEIGHT 64                  // OLED display height, in pixels


// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     4                  // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


// VARIABLES (will change)
// int buttonPressed = LOW;
// byte buttonPinNum = 2;
unsigned long currentMillis = 1;

// CONSTANTS (won't change)

const byte BTN1_PIN = 2;            // Function works on ANY pins!
// const byte BTN2_PIN = A1;           // Function works on ANY pins!
const byte LED_1 = 13;
// const byte LED_2 = 10;
const long serialRefresh = 100;     // How often to update the serial in millis


void setup() {

  Serial.begin(9600);

  currentMillis = millis;

  // DISPLAY
  // Clear the buffer
  display.clearDisplay();

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Don't proceed, loop forever
  }

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  pinMode(BTN1_PIN, INPUT_PULLUP);
  //  pinMode(BTN2_PIN, INPUT_PULLUP);
  pinMode(LED_1, OUTPUT);
  //  pinMode(LED_2, OUTPUT);
}

void loop() {
  if (buttonPressed(BTN1_PIN)) {
    Serial.println("Button 1 pressed!");
    display.clearDisplay();
    digitalWrite(LED_1, !digitalRead(LED_1)); // toogle the LED
    //    Serial.println(currentMillis);
  }

  /*
    if (buttonPressed(BTN2_PIN)) {
      Serial.println("Button 2 pressed!");
      digitalWrite(LED_1, !digitalRead(LED_1)); // toogle the LED
      digitalWrite(LED_2, !digitalRead(LED_2)); // toogle the LED
    }

    if ((millis - currentMillis) >= serialRefresh) {
      currentMillis += serialRefresh;
      Serial.println(state);
    }
  */

  printToScreen();
}



// Generic function to check if a button is pressed (allows ANY pins!)
int buttonPressed(byte buttonPinNum) {
  static unsigned long lastStates = 0xFFFFFFFFUL; // variable value preserved between function calls, only initialized once
  byte state = digitalRead(buttonPinNum);
  if (state != ((lastStates >> buttonPinNum) & 1UL)) {
    lastStates ^= 1UL << buttonPinNum; // toogle the state corrisponding to the button
    return state == LOW;
  }
  return false;
}

void printToScreen() {
  if ((millis - currentMillis) >= serialRefresh) {
    currentMillis += serialRefresh;
    display.clearDisplay();
    Serial.println("potayto");
    display.setTextSize(2);                // Draw 2X-scale text
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(4, 2);
    display.println("potahto");
    display.display();

  }
}
/*
  // Generic function to check if a button is pressed (allows ANY pins!)
  int buttonPressed(byte buttonPinNum) {
  static unsigned long lastStates = 0xFFFFFFFFUL; // variable value preserved between function calls, only initialized once
  byte state = digitalRead(buttonPinNum);
  if (state != ((lastStates >> buttonPinNum) & 1UL)) {
    lastStates ^= 1UL << buttonPinNum; // toogle the state corresponding to the button
    return state == LOW;
    Serial.println(state);
  }
  return false;
  Serial.println(state);
  }
*/


/*
  // CONSTANTS(won't change).
  // To set pin numbers:
  const int buttonPin = 2;               // the number of the pushbutton pin
  const int ledPin =  13;                // the number of the LED pin
  // To set timing
  const long serialInterval = 1000;      //Time between updating the serial with button state -milliseconds

  // variables will change:
  int buttonState = 0;                   // variable for reading the pushbutton status
  unsigned long currentMillis = 0;
  unsigned long previousMillis = 0;
  void setup() {

  currentMillis = millis;

  Serial.begin(9600);
  // initialize the LED pin as an output:
  pinMode(ledPin, OUTPUT);
  // initialize the pushbutton pin as an input:
  pinMode(buttonPin, INPUT_PULLUP);
  }


  void loop() {
  // read the state of the pushbutton value:
  buttonState = digitalRead(buttonPin);
  // Show the state of pushbutton on serial monitor

  //  if ((currentMillis - previousMillis) >= serialInterval) {
  //    previousMillis += serialInterval;
    Serial.println(buttonState);
  //  }
  // check if the pushbutton is pressed.
  // if it is, the buttonState is HIGH:
  if (buttonState == HIGH) {
    // turn LED on:
    digitalWrite(ledPin, HIGH);
  } else {
    // turn LED off:
    digitalWrite(ledPin, LOW);
  }
  // Added the delay so that we can see the output of button
   delay(100);
  }
*/
