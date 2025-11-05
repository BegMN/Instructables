#include <DS3231.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SPI.h>
#define OLED_RESET     4 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DS3231  rtc(A4, A5);				
Time t;									
const int VeranderK = 4;	
const int HuurK = 5;	
const int MinuK   = 6;
const int WysMy   = 7;
int hour;
int min;
String clock;
int number;
int count=0;
unsigned long cc=0;
void setup() {
  SPI.begin(); // Init SPI bus
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C); 
  display.clearDisplay();
  display.display();
	pinMode(VeranderK, INPUT);
	pinMode(HuurK, INPUT);
	pinMode(MinuK, INPUT);
  pinMode(WysMy,OUTPUT);
  rtc.begin();

}
void loop()
{	
  display.clearDisplay();
  display.setTextColor(WHITE); // or BLACK);
  display.setTextSize(2);
  display.setCursor(0,10); 
  display.print(clock);
  display.display();
//disp.write(clock);

if ((hour<=9) && (min>9)){
clock = '0' + String(hour) +':'+ String(min);
}
else if ((min<=9) && (hour>9)){
clock = String(hour) +':'+ '0' + String(min);
}
else if ((hour<=9) && (min<=9)){
clock = '0' + String(hour) + ':'+'0' + String(min);
}
else{
clock = String(hour) +':'+ String(min);
}
number = clock.toInt();	
   if (digitalRead(VeranderK) == LOW){
		delay(300);
		count++;
		if (count>7){
			count=0;
      digitalWrite(WysMy,LOW);
		} }
  if (count==3){  
    digitalWrite(WysMy,HIGH);
	if (digitalRead(HuurK) == LOW){
		delay(300);
			if (hour>22){
				hour=0;
			}
			else{
				hour++;
			}
   rtc.setTime(hour, min, 0);
	}
      if (digitalRead(MinuK) == LOW){ 
        delay(300);
			if (min>58){
				min=0;
			}
			else{
				min++;
			}   }
      rtc.setTime(hour, min, 0);  
		}
 else{
	t = rtc.getTime();
	hour = t.hour;
	min = t.min;
 }  }
