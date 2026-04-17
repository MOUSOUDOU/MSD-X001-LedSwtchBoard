#include <Adafruit_NeoPixel.h>

#define LED_CRTL_PIN 8

#define BUTTON_R_PLUS  5
#define BUTTON_R_MINUS 2
#define BUTTON_G_PLUS  6
#define BUTTON_G_MINUS 1
#define BUTTON_B_PLUS  7
#define BUTTON_B_MINUS 0
#define BUTTON_ALL_PLUS  4
#define BUTTON_ALL_MINUS 3

unsigned long lastButtonPressTime[10];
const int debounceDelay = 20;
boolean lastButtonState[10] = {LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW};
boolean buttonEnabled[10] = {true, true, true, true, true, true, true, true, true, true};

int buttonPins[] = {BUTTON_R_PLUS, BUTTON_R_MINUS, BUTTON_G_PLUS, BUTTON_G_MINUS, BUTTON_B_PLUS, BUTTON_B_MINUS, BUTTON_ALL_PLUS, BUTTON_ALL_MINUS};

#define NUMPIXELS      300
Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUMPIXELS, LED_CRTL_PIN, NEO_GRB + NEO_KHZ800);

String inputString = "";
bool stringComplete = false;
int red, green, blue;

void setup() {
  Serial.begin(9600);
  inputString.reserve(200);
  strip.begin();
  strip.show();
  
  for (int i = 0; i < 8; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  red = 0;
  green = 0;
  blue = 0;
}

void loop() {
  for (int i = 0; i < 8; i++) {
    int pin = buttonPins[i];
    boolean currentButtonState = digitalRead(pin);

    if (currentButtonState != lastButtonState[i]) {
      lastButtonPressTime[i] = millis();
    }

    if ((millis() - lastButtonPressTime[i]) > debounceDelay) {
      if (currentButtonState == HIGH && buttonEnabled[i]) {
        buttonEnabled[i] = false;
        
        switch (pin) {
          case BUTTON_R_PLUS:     red   += 20; break;
          case BUTTON_R_MINUS:    red   -= 20; break;
          case BUTTON_G_PLUS:     green += 20; break;
          case BUTTON_G_MINUS:    green -= 20; break;
          case BUTTON_B_PLUS:     blue  += 20; break;
          case BUTTON_B_MINUS:    blue  -= 20; break;
          case BUTTON_ALL_PLUS:   red   += 20; green += 20; blue += 20; break;
          case BUTTON_ALL_MINUS:  red   -= 20; green -= 20; blue -= 20; break;
        }
        
        red = constrain(red, 0, 255);
        green = constrain(green, 0, 255);
        blue = constrain(blue, 0, 255);

        printInfo();

        setAllPixels(red, green, blue);
        
      } else if (currentButtonState == LOW) {
        buttonEnabled[i] = true;
      }
    }

    lastButtonState[i] = currentButtonState;
  }
  
  if (stringComplete) {
    if(inputString.startsWith("RGB=")) {
      int firstCommaIndex = inputString.indexOf(',');
      int secondCommaIndex = inputString.indexOf(',', firstCommaIndex + 1);
      
      red = inputString.substring(4, firstCommaIndex).toInt();
      green = inputString.substring(firstCommaIndex + 1, secondCommaIndex).toInt();
      blue = inputString.substring(secondCommaIndex + 1).toInt();
      
      setAllPixels(red, green, blue);
    }
    else if(inputString.startsWith("PRINT_INFO")) {
      printInfo();
    }
    
    inputString = "";
    stringComplete = false;
  }
}

void printInfo() {
  Serial.print("RGB=");
  Serial.print(red);
  Serial.print(",");
  Serial.print(green);
  Serial.print(",");
  Serial.println(blue);
}

void setAllPixels(int r, int g, int b) {
  for(int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, strip.Color(r, g, b));
  }
  strip.show();
}

void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    inputString += inChar;
    if (inChar == '\r') {
      stringComplete = true;
    }
  }
}
