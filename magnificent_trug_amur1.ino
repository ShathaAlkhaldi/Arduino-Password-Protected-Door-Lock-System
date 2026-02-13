#include <Keypad.h>
#include <LiquidCrystal.h>
#include <Servo.h>

Servo myservo;
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

#define Password_Lenght 7 // Give enough room for six chars + NULL char
int pos = 0;    // variable to store the servo position
char Data[Password_Lenght]; // 6 is the number of chars it can hold + the null char = 7
char Master[Password_Lenght] = "123456"; // Correct password
byte data_count = 0;
bool door = false; // false means door is closed
char customKey;

const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

byte rowPins[ROWS] = {1, 2, 3, 4}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {5, 6, 7}; //connect to the column pinouts of the keypad
Keypad customKeypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS); //initialize an instance of class NewKeypad

void setup() {
  myservo.attach(9);
  ServoClose();
  lcd.begin(16, 2);
  lcd.print(" Arduino Door");
  lcd.setCursor(0, 1);
  lcd.print("--Look project--");
  delay(3000);
  lcd.clear();
}

void loop() {
  if (door) { // Door is open
    lcd.setCursor(0, 0);
    lcd.print("Press '#' to Close");
    customKey = customKeypad.getKey();
    if (customKey == '#') {
      lcd.clear();
      ServoClose();
      lcd.print("  Door is Closed");
      delay(3000);
      lcd.clear();
      door = false; // Set door to closed state
    }
  } else {
    Open(); // Check for password to open the door
  }
}

void clearData() {
  while (data_count != 0) {
    Data[data_count--] = 0; // Clear array for new data
  }
}

void ServoOpen() {
  for (pos = 0; pos <= 180; pos += 5) { 
    myservo.write(pos);
    delay(15);
  }
}

void ServoClose() {
  for (pos = 180; pos >= 0; pos -= 5) { 
    myservo.write(pos);
    delay(15);
  }
}

void Open() {
  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");
  customKey = customKeypad.getKey();
  if (customKey) {
    Data[data_count] = customKey; // Store char into data array
    lcd.setCursor(data_count, 1); 
    lcd.print(Data[data_count]); // Print char at said cursor
    data_count++; // Increment data array index
  }

  if (data_count == Password_Lenght - 1) { // Password length reached
    lcd.clear();
    if (!strcmp(Data, Master)) { // Check if password is correct
      ServoOpen();
      lcd.print("  Door is Open");
      delay(3000);
      lcd.clear();
      door = true; // Set door to open state
    } else {
      lcd.print("Wrong Password");
      delay(2000);
      lcd.clear();
    }
    clearData(); // Clear entered data for next attempt
  }
}