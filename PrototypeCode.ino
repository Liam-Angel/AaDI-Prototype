#include <LiquidCrystal_I2C.h>


const int button1pin = 4;
const int metalPin = A1;
const int pot1pin = A0;
const int backLight = 8;

int cursor[2] = {0, 0};
bool pressed;
bool showChar = true;
int blinkInterval = 1000;
String userInput;

unsigned long currentMillis = 0;
unsigned long previousBlink = 0;

LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x3F for a 16 chars and 2 line display

byte customChar[] = 
{
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B11111
};

void setup()
{
  pinMode(button1pin, INPUT);
  pinMode(pot1pin, INPUT);

  Serial.begin(9600);

  lcd.init();
  lcd.clear();        
  lcd.backlight();
  lcd.setCursor(0,0);      // Make sure backlight is on
}


void loop()
{
  currentMillis = millis();

  if(metalTouch() < 100)
  {
    cursor[0] = 0;
    cursor[1] = 0;
    digitalWrite(backLight, HIGH);
    LCD();
  }
  else
  {
    digitalWrite(backLight, LOW);
    lcd.clear();
  }

}

int metalTouch()
{
  int activate = analogRead(metalPin);
  Serial.println(activate);
  return (activate);
}



void LCD()
{
  int button1 = digitalRead(button1pin);
  int pot1 = analogRead(pot1pin);
  String alph[] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", " "}; 
  int charSelect = map(pot1, 0, 1023, 0, 27);

  lcd.setCursor(cursor[0], cursor[1]);

 
  lcd.print(alph[charSelect]);

  
  if(button1 == 0)
  {
    pressed = false;
  }

  if (button1 == 1 && pressed == false)
  {
    //Serial.println(cursor[0]);
    pressed = true;
    lcd.print(alph[charSelect]);
    userInput += alph[charSelect];
    cursor[0] = cursor[0] + 1;

    Serial.println(userInput);
  }

  if (cursor[0] > 15)
  {
    if (cursor[1] == 1)
    {
      cursor[1] = 0;
      cursor[0] = 0;
    }
    else
    {
      cursor[0] = 0;
      cursor[1] = 1;
    }
    
  }

}


