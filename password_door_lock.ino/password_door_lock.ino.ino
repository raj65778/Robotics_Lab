
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>        //servo motor not used in this lab , 
#include <Keypad.h>

Servo lockServo;

const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
  { '1', '2', '3' },
  { '4', '5', '6' },
  { '7', '8', '9' },
  { '*', '0', '#' }
};

byte rowPins[ROWS] = { 9, 8, 7, 6 };
byte colPins[COLS] = { 5, 4, 3 };
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int lockedPosition = 0;
const int unlockedPosition = 90;
const char* password = "4321";    //set password here
String inputPassword = "";    
boolean doorLocked = true;
LiquidCrystal_I2C lcd(0x27, 16, 2);


void setup() {
  lcd.begin();   //lcd.init()  instead lcd.begin()
  lcd.backlight();
  lockServo.attach(10);
  lockServo.write(lockedPosition);
  lcd.print("Enter Password:");
}


void loop() {
  char key = keypad.getKey();
  if (key) {
    if (key == '#') {
      if (inputPassword == password) {
        unlockDoor();
        inputPassword = "";
        lcd.clear();
        lcd.print("Door Unlocked");
        delay(2000);
        lcd.clear();
        lcd.print("Enter Password:");
      } else {
        inputPassword = "";
        lcd.clear();
        lcd.print("Wrong Password!");
        delay(2000);
        lcd.clear();
        lcd.print("Enter Password:");
      }
    } else {
      inputPassword += key;
      lcd.setCursor(inputPassword.length(), 1);
      lcd.print('*');
    }
  }
}  //void loop close

void unlockDoor() {
  if (doorLocked) {
    lockServo.write(unlockedPosition);
    doorLocked = false;
  }
}

void lockDoor() {
  if (!doorLocked) {
    lockServo.write(lockedPosition);
    doorLocked = true;
  }
}
