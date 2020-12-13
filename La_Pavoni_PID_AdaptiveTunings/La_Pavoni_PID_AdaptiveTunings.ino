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


//--------------- PID ---------------
#define PIN_INPUT 0
#define PIN_OUTPUT 3


//--------------- SENSOR ---------------
int pinTemp = A1;                     //This is where our Output data goes


//--------------- DISPLAY ---------------
#define SCREEN_WIDTH 128              // OLED display width, in pixels
#define SCREEN_HEIGHT 64              // OLED display height, in pixels


// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     4              // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


//--------------- PID ---------------
//Define Variables we'll be connecting to
double Setpoint, Input, Output;

//Define the aggressive and conservative Tuning Parameters
double aggKp = 4, aggKi = 0.2, aggKd = 1;
double consKp = 1, consKi = 0.05, consKd = 0.25;

//Specify the links and initial tuning parameters
PID myPID(&Input, &Output, &Setpoint, consKp, consKi, consKd, DIRECT);

//--------------- TIMEKEEPING ---------------
// Generally, you should use "unsigned long" for variables that hold time
// The value will quickly become too large for an int to store

// VARIABLES (will change)
unsigned long currentMillis = 0;      // stores the value of millis() in each iteration of loop()
unsigned long previousMillis = 0;     // will store last time screen was updated
unsigned long previousFlip = 0;       // will store last time screen was inverted
byte OLEDinverted = LOW;           //   LOW = off

// CONSTANTS (won't change)
const long screenRefresh = 1000;      // how frequently to refresh the screen (milliseconds)
const long screenFlip = 10000;        // how frequently to invert the OLED display
const long flipDuration = 2000;       // how long the OLED should remain inverted
//==================================================

void setup()  {
  // put your setup code here, to run once:
  Serial.begin(9600);

  // DISPLAY
  // Clear the buffer
  display.clearDisplay();

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Don't proceed, loop forever
  }

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  // Draw a single pixel in white
  display.drawPixel(0, 0, SSD1306_WHITE);
  display.display();
  delay(10);

  /*  // Invert and restore display, pausing in-between
    display.invertDisplay(true);
    delay(100);
    display.invertDisplay(false);
    delay(100);
    display.invertDisplay(true);
    delay(100);
    display.invertDisplay(false);
    delay(100);
  */

  //  testdrawtriangle();  // Draw triangles (outlines)
  //  testfilltriangle();  // Draw triangles (filled)


  // PID
  //initialize the variables we're linked to
  Input = analogRead(PIN_INPUT);
  Setpoint = 100;

  //turn the PID on
  myPID.SetMode(AUTOMATIC);
}

void loop() {
  // DISPLAY
  currentMillis = millis();
  testscrolltext();                   // Draw scrolling text
  flipTheScreen();                    // invert the screen as a screensaver
  // delay(10000);

  // PID
  Input = analogRead(PIN_INPUT);

  double gap = abs(Setpoint - Input); //distance away from setpoint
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
}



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




void testscrolltext(void) {
  // SENSOR
  int temp = analogRead(pinTemp);     //Read the analog pin
  temp = temp * 0.48828125;           // convert output (mv) to readable celcius

  // DISPLAY
  display.clearDisplay();

  display.setTextSize(2);             // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(4, 2);
  // display.println(F("temp"));
  // display.println(F("setpoint"));
  // display.print(F("Input"));
  // display.print(F("Output"));

  // TEMP
  display.print(F("T"));
  display.setTextSize(1);             // Draw 1X-scale text
  display.println (" ");              // prints space to the right of "s"
  display.print(F("  emp:"));         // adds two spaces before "emp" so it does not overlap "T"
  display.setCursor(75, 2);
  display.setTextSize(2);             // Draw 2X-scale text
  display.print(temp);
  display.println("F");

  // SETPOINT
  display.setCursor(4, 20);
  display.print(F("S"));
  display.setTextSize(1);             // Draw 1X-scale text
  display.println (" ");              // prints space to the right of "S"
  display.print(F("   et:"));     // adds two spaces before "etpoint" so it does not overlap "S"
  display.setCursor(40, 20);
  display.setTextSize(2);             // Draw 1X-scale text
  display.print(Setpoint);
  display.println("F");

  // DISPLAY PID K-VALUES
  display.setCursor(14, 40);
  display.setTextSize(2);             // Draw 2X-scale text
  display.print("K");
  display.setTextSize(1);             // Draw 1X-scale text
  display.print("P");
  display.setCursor(52, 40);
  display.setTextSize(2);             // Draw 2X-scale text
  display.print("K");
  display.setTextSize(1);             // Draw 1X-scale text
  display.print("I");
  display.setCursor(90, 40);
  display.setTextSize(2);             // Draw 2X-scale text
  display.print("K");
  display.setTextSize(1);             // Draw 1X-scale text
  display.print("D");
  display.setTextSize(1);             // Draw 2X-scale text
  display.setCursor(14, 56);
  display.print(consKp);
  display.setCursor(52, 56);
  display.print(consKi);
  display.setCursor(90, 56);
  display.print(consKd);


  // display.println(Setpoint);       // pass by reference-->"&Input" let you modify the original, pass by value-->"Input" passes a copy of the value

  //  currentMillis = millis();

  if (currentMillis - previousMillis >= screenRefresh) {
    previousMillis += screenRefresh;
    display.display();      // Show initial text
    Serial.print("currentMillis:");   // prints time since program started
    Serial.println(currentMillis);    // prints time since program started
  }

  /*  if (currentMillis - previousFlip >= screenFlip) {
      previousFlip += screenFlip;
      display.invertDisplay(true);      //
      Serial.print("previousFlip:");    // prints time since program started
      Serial.println(previousFlip);     // prints time since program started
    }
  */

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
      Serial.print("previousFlip:");   // prints time since program started
      Serial.println(previousFlip);    // prints time since program started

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
      Serial.print("previousFlip:");   // prints time since program started
      Serial.println(previousFlip);    // prints time since program started
    }
  }
}

//=====================================

//========================================FIN
