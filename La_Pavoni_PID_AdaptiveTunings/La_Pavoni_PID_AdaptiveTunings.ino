/********************************************************
   PID Adaptive Tuning Example
   One of the benefits of the PID library is that you can
   change the tuning parameters at any time.  this can be
   helpful if we want the controller to be agressive at some
   times, and conservative at others.   in the example below
   we set the controller to use Conservative Tuning Parameters
   when we're near setpoint and more agressive Tuning
   Parameters when we're farther away.
 ********************************************************/
//--------------- PID libraries ---------------
#include <PID_v1.h>


//--------------- DISPLAY libraries ---------------
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


/*********************************************
                  PID
*********************************************/
#define PIN_INPUT 0                       // Thia is the pin where PID goes to check for temp data
#define PIN_OUTPUT 3

//--------------- SENSOR ---------------
int pinTemp = A0;                         //This is where our Output data goes
int temp = analogRead(pinTemp);           //Read the analog pin

//=============== PID ===============//
//Define Variables we'll be connecting to
double Setpoint, Input, Output;

//Define the aggressive and conservative Tuning Parameters
double aggKp = 4, aggKi = 0.2, aggKd = 1;
double consKp = 1, consKi = 0.05, consKd = 0.25;

//Specify the links and initial tuning parameters
PID myPID(&Input, &Output, &Setpoint, consKp, consKi, consKd, DIRECT);
//=====================================

/*********************************************
                  UI
*********************************************/
//--------------- DISPLAY ---------------
#define SCREEN_WIDTH 128                  // OLED display width, in pixels
#define SCREEN_HEIGHT 64                  // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     4                  // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//--------------- BUTTONS ---------------
// CONSTANTS(won't change).
// To set pin numbers:
const int BUTTON_1_PIN = 2;               // Button 1 (up)  the number of the pushbutton pin
const int BUTTON_2_PIN = 4;               // Button 2 (down)  the number of the pushbutton pin
const int BUTTON_3_PIN = 7;               // Button 3 (mode)  the number of the pushbutton pin
const int ledPin =  13;                   // the number of the LED pin

#define SAVE_DELAY   10000

// VARIABLES (will change)
int buttonState = 0;                      // variable for reading the pushbutton status
double milkSetPoint = 110;
double espressoSetPoint = 93;
byte mode = 0; // 1 = Milk, 0 = Coffee
byte setpointSaved = 1; // 1 = Yes, 0 = No
unsigned long previousDisplay = 0;
unsigned long previousButton = 0;

//--------------- TIMEKEEPING ---------------
// Generally, you should use "unsigned long" for variables that hold time
// The value will quickly become too large for an int to store

// VARIABLES (will change)
unsigned long currentMillis = 0;          // stores the value of millis() in each iteration of loop()
unsigned long previousMillis = 0;         // will store last time screen was updated
unsigned long previousFlip = 0;           // will store last time screen was inverted
unsigned long serialTime;                 // this will help us know when to talk with processing
unsigned long previousDebounce = 0;       // last time a button press was registered - PG added
unsigned long debounceDelay = 40;         // the debounce time; increase if the output flickers - PG added
byte OLEDinverted = LOW;                  // LOW = off

// CONSTANTS (won't change)
const long screenRefresh = 500;           // how frequently to refresh the screen (milliseconds)
const long screenFlip = 20000;            // how frequently to invert the OLED display
const long flipDuration = 10000;          // how long the OLED should remain inverted
//==================================================


void setup()                              // put your setup code here, to run once:
{
  Serial.begin(9600);                     // initialize the serial link with processing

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

  // Draw a single pixel in white
  display.drawPixel(0, 0, SSD1306_WHITE);
  display.display();
  delay(10);

  // PID
  //initialize the variables we're linked to
  Input = 100; // analogRead(PIN_INPUT);
  Setpoint = 100;
  Setpoint = 70;                          // REMOVE BEFORE FLIGHT -This line is a test to make sure mode-switching correctly sets setpoint from EEPROM
  
  //turn the PID on
  myPID.SetMode(AUTOMATIC);

  // BUTTONS
  pinMode(ledPin, OUTPUT);
  // Pin configuration /initialize the pushbutton pin as an input:
  pinMode(BUTTON_1_PIN, INPUT_PULLUP);
  pinMode(BUTTON_2_PIN, INPUT_PULLUP);
  pinMode(BUTTON_3_PIN, INPUT_PULLUP);
}

void loop() {
  // PID
  // Input = analogRead(PIN_INPUT);
  checkTemp();

  double gap = abs(Setpoint - Input);     //distance away from setpoint
  if (gap < 10)
  { //we're close to setpoint, use conservative tuning parameters
    myPID.SetTunings(consKp, consKi, consKd);
  }
  else
  {
    //we're far from setpoint, use aggressive tuning parameters
    myPID.SetTunings(aggKp, aggKi, aggKd);
  }

  myPID.Compute();
  analogWrite(PIN_OUTPUT, Output);

  // DISPLAY
  currentMillis = millis();
  if (currentMillis - previousMillis >= screenRefresh) {
    previousMillis += screenRefresh;
    textUI();
  }
  flipTheScreen();                                 // invert the screen as a screensaver

  //send-receive with processing if it's time
  if (millis() > serialTime)
  {
    SerialReceive();
    SerialSend();
    serialTime += 500;
  }

  // BUTTONS
  if ( (millis() - previousDebounce) > debounceDelay) {
    previousDebounce = millis(); //set the current time

    /*
      // Check for button presses
      }
      if (buttonPressed(BUTTON_2_PIN)) {
        setpointSaved = 1; // Lie and say that things have been saved >:)
        Serial.println(F("changes to setpoint discarded"));
        // Switch Modes!
        mode = 1 - mode; // Toggles the mode back and forth
        // recall the saved value for the new mode
        if (mode == 1) {
          Setpoint = milkSetPoint;
          Serial.print(F("Steaming: "));
          Serial.println(Setpoint);
        }
        if (mode == 0) {
          Setpoint = espressoSetPoint;
          Serial.print(F("Espresso: "));
          Serial.println(Setpoint);
        }
      }
    */

    if (buttonPressed(BUTTON_1_PIN) ) {
      //digitalWrite(ledPin, HIGH);
      digitalWrite(ledPin, !digitalRead(ledPin)); // toogle the LED --Set the LED pin to the opposite of what the LED pin currently reads as
      previousButton = currentMillis;             // reset the button delay
      Setpoint++;                                 // C++ equivalent to "Setpoint += 1;"
      setpointSaved = 0;                          // Note that the set point now requires saving
      textUI();
    }
    if (buttonPressed(BUTTON_2_PIN) ) {
      //digitalWrite(ledPin, LOW);
      digitalWrite(ledPin, !digitalRead(ledPin)); // toogle the LED
      previousButton = currentMillis; // reset the button delay
      Setpoint--;                                 // C++ equivalent to "Setpoint -= 1;" /Decrease the target setpoint by 1
      setpointSaved = 0;                          // Note that the set point now requires saving
      textUI();
    }
    if (buttonPressed(BUTTON_3_PIN)) {
      setpointSaved = 1;                          // Lie and say that things have been saved >:)
      Serial.println(F("changes to setpoint discarded"));
      // Switch Modes!
      mode = 1 - mode;                            // Toggles the mode back and forth
      // recall the saved value for the new mode
      if (mode == 1) {
        Setpoint = milkSetPoint;
        Serial.print(F("Steaming: "));
        Serial.println(Setpoint);
      }
      if (mode == 0) {
        Setpoint = espressoSetPoint;
        Serial.print(F("Espresso: "));
        Serial.println(Setpoint);
      }
    }
    // updateSetpoint();
  }
  timeToSave();
}

/*

  void updateSetpoint(){
  display.clearDisplay();
  display.setCursor(40, 20);
  display.setTextSize(2);                // Draw 1X-scale text
  display.print(Setpoint);
  display.println("C");
  display.display();
  }
*/

void testdrawtriangle(void) {
  display.clearDisplay();

  for (int16_t i = 0; i < max(display.width() * 2, display.height()); i += 7) {
    display.drawTriangle(
      display.width() / 2  , display.height() / 2 - i,
      display.width() / 2 - i, display.height() / 2 + i,
      display.width() / 2 + i, display.height() / 2 + i, SSD1306_WHITE);
    display.display();
    delay(1);
  }

  //  delay(1000);
}

void testfilltriangle(void) {
  display.clearDisplay();

  for (int16_t i = max(display.width() * 2, display.height()); i > 0; i -= 7) {
    // The INVERSE color is used so triangles alternate white/black
    display.fillTriangle(
      display.width() / 2  , display.height() / 2 - i,
      display.width() / 2 - i, display.height() / 2 + i,
      display.width() / 2 + i, display.height() / 2 + i, SSD1306_INVERSE);
    display.display();
    delay(1);
  }

  delay(100);
}

void checkTemp(void) {
  // SENSOR
  Input = analogRead(PIN_INPUT);
  Input = Input / 4;

  int temp = analogRead(pinTemp);         // pinTemp is the analog (mv)data coming from the designated pin
  temp = pinTemp * 0.48828125;            // convert output (mv) to readable celcius
}

void textUI(void) {
  // DISPLAY
  display.clearDisplay();

  display.setTextSize(2);                // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(4, 2);
  // display.println(F("temp"));
  // display.println(F("setpoint"));
  // display.print(F("Input"));
  // display.print(F("Output"));

  // TEMP
  display.print(F("T"));
  display.setTextSize(1);                // Draw 1X-scale text
  display.println (" ");                 // prints space to the right of "s"
  display.print(F("  emp:"));            // adds two spaces before "emp" so it does not overlap "T"
  display.setCursor(40, 2);
  display.setTextSize(2);                // Draw 2X-scale text
  display.print(Input);
  display.println("C");

  // SETPOINT
  display.setCursor(5, 20);
  display.print(F("S"));
  display.setTextSize(1);                // Draw 1X-scale text
  display.println (" ");                 // prints space to the right of "S"
  display.print(F("   et:"));            // adds two spaces before "etpoint" so it does not overlap "S"
  display.setCursor(40, 20);
  display.setTextSize(2);                // Draw 1X-scale text
  display.print(Setpoint);
  display.println("C");

  // DISPLAY PID K-VALUES
  display.setCursor(14, 40);
  display.setTextSize(2);                // Draw 2X-scale text
  display.print("K");
  display.setTextSize(1);                // Draw 1X-scale text
  display.print("P");
  display.setCursor(52, 40);
  display.setTextSize(2);                // Draw 2X-scale text
  display.print("K");
  display.setTextSize(1);                // Draw 1X-scale text
  display.print("I");
  display.setCursor(90, 40);
  display.setTextSize(2);                // Draw 2X-scale text
  display.print("K");
  display.setTextSize(1);                // Draw 1X-scale text
  display.print("D");
  display.setTextSize(1);                // Draw 2X-scale text
  display.setCursor(14, 56);
  display.print(myPID.GetKp());
  display.setCursor(52, 56);
  display.print(myPID.GetKi());
  display.setCursor(90, 56);
  display.print(myPID.GetKd());

  display.display();      // Show initial text
  // display.println(Setpoint);          // pass by reference-->"&Input" let you modify the original, pass by value-->"Input" passes a copy of the value

  //  currentMillis = millis();
}

void flipTheScreen() {

  if (OLEDinverted == LOW) {
    // if the screen is not inverted, we must wait for the interval to expire before flipping it
    if (currentMillis - previousFlip >= screenFlip) {
      // time is up, so change the state to HIGH
      OLEDinverted = HIGH;
      display.invertDisplay(true);
      // and save the time when we made the change
      previousFlip += screenFlip;
      // NOTE: The previous line could alternatively be
      //              previousFlip = currentMillis
      //        which is the style used in the BlinkWithoutDelay example sketch
      //        Adding on the interval is a better way to ensure that succesive periods are identical
      // Serial.print("previousFlip:");   // prints time since program started
      // Serial.println(previousFlip);    // prints time since program started

    }
  }
  else {  // i.e. if invertDisplay is HIGH

    // if the screen is inverted, we must wait for the duration to expire before flipping it to normal
    if (currentMillis - previousFlip >= flipDuration) {
      // time is up, so change the state to LOW
      OLEDinverted  = LOW;
      display.invertDisplay(false);
      // and save the time when we made the change
      previousFlip += flipDuration;
      // Serial.print("previousFlip:");   // prints time since program started
      // Serial.println(previousFlip);    // prints time since program started
    }
  }
}

/********************************************
   Serial Communication functions / helpers
 ********************************************/

union {                // This Data structure lets
  byte asBytes[24];    // us take the byte array
  float asFloat[6];    // sent from processing and
}                      // easily convert it to a
foo;                   // float array

/*
  // getting float values from processing into the arduino
  // was no small task.  the way this program does it is
  // as follows:
  //  * a float takes up 4 bytes.  in processing, convert
  //    the array of floats we want to send, into an array
  //    of bytes.
  //  * send the bytes to the arduino
  //  * use a data structure known as a union to convert
  //    the array of bytes back into an array of floats

  //  the bytes coming from the arduino follow the following
  //  format:
  //  0: 0=Manual, 1=Auto, else = ? error ?
  //  1: 0=Direct, 1=Reverse, else = ? error ?
  //  2-5: float setpoint
  //  6-9: float input
  //  10-13: float output
  //  14-17: float P_Param
  //  18-21: float I_Param
  //  22-245: float D_Param
*/
void SerialReceive() {

  // read the bytes sent from Processing
  int index = 0;
  byte Auto_Man = -1;
  byte Direct_Reverse = -1;
  while (Serial.available() && index < 26)
  {
    if (index == 0) Auto_Man = Serial.read();
    else if (index == 1) Direct_Reverse = Serial.read();
    else foo.asBytes[index - 2] = Serial.read();
    index++;
  }

  // if the information we got was in the correct format,
  // read it into the system
  if (index == 26  && (Auto_Man == 0 || Auto_Man == 1) && (Direct_Reverse == 0 || Direct_Reverse == 1))
  {
    Setpoint = double(foo.asFloat[0]);
    //Input=double(foo.asFloat[1]);       // * the user has the ability to send the
    //   value of "Input"  in most cases (as
    //   in this one) this is not needed.
    if (Auto_Man == 0)                    // * only change the output if we are in
    { //   manual mode.  otherwise we'll get an
      Output = double(foo.asFloat[2]);    //   output blip, then the controller will
    }                                     //   overwrite.

    double p, i, d;                       // * read in and set the controller tunings
    p = double(foo.asFloat[3]);           //
    i = double(foo.asFloat[4]);           //
    d = double(foo.asFloat[5]);           //
    myPID.SetTunings(p, i, d);            //

    if (Auto_Man == 0) myPID.SetMode(MANUAL); // * set the controller mode
    else myPID.SetMode(AUTOMATIC);             //

    if (Direct_Reverse == 0) myPID.SetControllerDirection(DIRECT); // * set the controller Direction
    else myPID.SetControllerDirection(REVERSE);          //
  }
  Serial.flush();                         // * clear any random data from the serial buffer
}

// unlike our tiny microprocessor, the processing ap
// has no problem converting strings into floats, so
// we can just send strings.  much easier than getting
// floats from processing to here no?
void SerialSend() {
  Serial.print("PIDCONTROL ");
  Serial.print(Setpoint);
  Serial.print(" ");
  Serial.print(Input);
  Serial.print(" ");
  Serial.print(Output);
  Serial.print(" ");
  Serial.print(myPID.GetKp());
  Serial.print(" ");
  Serial.print(myPID.GetKi());
  Serial.print(" ");
  Serial.print(myPID.GetKd());
  Serial.print(" ");
  if (myPID.GetMode() == AUTOMATIC) Serial.print("Automatic");
  else Serial.print("Manual");
  Serial.print(" ");
  if (myPID.GetDirection() == DIRECT) Serial.println("Direct");
  else Serial.println("Reverse");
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

void timeToSave() {
  // Check if it's time to save the Setpoint
  if ((currentMillis - previousButton >= SAVE_DELAY) and (setpointSaved == 0)) {
    // Save the things!
    if (mode == 1) {
      milkSetPoint = Setpoint;
    }
    if (mode == 0) {
      espressoSetPoint = Setpoint;
    }
    Serial.print(F("I saved the current Setpoint of: "));
    Serial.println(Setpoint);
    setpointSaved = 1; // Note that things have been saved
    Serial.print(F("setpointSaved:"));
    Serial.println(setpointSaved);
  }
}
/*
void buttonCheck() {
  // read the state of the pushbutton value:
  buttonState = digitalRead(BUTTON_1_PIN);
  if ( (millis() - previousDebounce) > debounceDelay) {

    // check if the pushbutton is pressed.
    // if it is, the buttonState is HIGH:
    if (buttonState == HIGH) {
      // turn LED on:
      digitalWrite(ledPin, HIGH);
      Setpoint += 1;                         // Increase the target setpoint by 1
      previousDebounce = millis(); //set the current time
    }
    else {
      // turn LED off:
      digitalWrite(ledPin, LOW);
      previousDebounce = millis(); //set the current time
    }
  }
}

void buttonCheck4() {
  // read the state of the pushbutton value:
  buttonState = digitalRead(BUTTON_2_PIN);

  if (buttonState == LOW) {
    // turn LED on:
    digitalWrite(ledPin, HIGH);
    Setpoint -= 1;                         // Decrease the target setpoint by 1
  } else {
    // turn LED off:
    digitalWrite(ledPin, LOW);
  }
  // Added the delay so that we can see the output of button
  delay(40);
}
*/
//=====================================

//========================================FIN
