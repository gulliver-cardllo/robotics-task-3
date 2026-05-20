
#include <Adafruit_NeoPixel.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#define LED_PIN 13

#define LED_COUNT 6
LiquidCrystal_I2C lcd1(0x27, 16, 2);
int ACTIVE_LEDS = 6;
const int buttonpin = 2;
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
volatile unsigned long lastDebounceTime = 0;  
volatile unsigned long debounceDelay = 200;  
volatile int lastButtonState = LOW;
const int startbtn = 8;
volatile uint32_t activeColor = 0;
volatile bool colorCheck = false;








byte Character[8] =
{
0b11011,
0b10010,
0b11011, 
0b00100,
0b01100,
0b10001,
0b10001,
0b01110
};

void setup() {
  bool win;
  strip.begin();           
  strip.show();            
  strip.setBrightness(5); 
  lcd1.init();
  lcd1.backlight();
  lcd1.clear();
  lcd1.setCursor(0, 0);
  pinMode(buttonpin, INPUT_PULLUP);
  Serial.begin(9600);
  lcd1.createChar(0, Character);
  attachInterrupt(digitalPinToInterrupt(buttonpin),interuptHandle, FALLING);
  menu();
}

void menu(){
  lcd1.setCursor(1,0);
  lcd1.print("Non Functional Game");
  lcd1.setCursor(3,1);
  lcd1.print("Dont Play");
  lcd1.setCursor(1,1);
  lcd1.write(0);
  lcd1.setCursor(14,1);
  lcd1.write(0);
}

void loop() {
  
gamewipe();

if (ACTIVE_LEDS <= 0){
  uint32_t firstPixelColour = strip.getPixelColor(0);
  Serial.println(firstPixelColour); 
  bool win = false;
    
  for (int i = 0; i < 5; i++){
      if (strip.getPixelColor(i) != firstPixelColour){
     	 win = false; 
         break;
      }
  
    }
 
  if (win == true){
	 Serial.println("Game Won...");
    delay(100);
    gamewin();
  }
  else 
  {
     Serial.println("Game Lost");
    delay(100);
   gamelost();
  }
 }
  if (digitalRead(startbtn) == HIGH){
    lcd1.clear();
  }
  
}
void gamewin(){
  lcd1.clear();
  lcd1.println("You Won!!");
}

void gamelost(){
  lcd1.clear();
  lcd1.println("You Lost!!");
}
void interuptHandle(){
  unsigned long interruptTime = millis();
  if (interruptTime - lastDebounceTime > debounceDelay){
  	activeColor = strip.getPixelColor(ACTIVE_LEDS);
  	interuptfunc();
    ACTIVE_LEDS--;
  }
  lastDebounceTime = interruptTime;  
}




void interuptfunc(){
    Serial.println("Button pressed");
  	Serial.println(activeColor);
  	

}






void gamewipe(){
  colorWipe(strip.Color(246, 0, 0), 50);
  colorWipe(strip.Color(255, 140, 0), 50);
  colorWipe(strip.Color(255, 238, 0), 50);
  colorWipe(strip.Color(72, 21, 170), 50);
  colorWipe(strip.Color(77, 233, 76), 50);
  colorWipe(strip.Color(55, 131, 255), 50);
}

 

void colorWipe(uint32_t color, int wait) {
  for(int i=0; i<ACTIVE_LEDS; i++) { 
    strip.setPixelColor(i, color);        
    strip.show();
    delay(wait);                     
  }
}

