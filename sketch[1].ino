#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"  //Here your Blynk Console details
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"


#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>
#include <LiquidCrystal_I2C.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

Servo doorServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
#define SERVO_PIN      18
#define RED_LED        26
#define GREEN_LED      27

bool doorUnlocked = false;
unsigned long unlockTime = 0;
const unsigned long AUTO_LOCK_TIME = 10000;

BlynkTimer timer;

void updateDashboard()
{
  if (doorUnlocked)
  {
    Blynk.virtualWrite(V1, "Door Unlocked");
    Blynk.virtualWrite(V2, 255); 
  }
  else
  {
    Blynk.virtualWrite(V1, "Door Locked");
    Blynk.virtualWrite(V2, 0);
  }
}

void lockDoor()
{
  doorServo.write(0);

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Door Status:");
  lcd.setCursor(0, 1);
  lcd.print("LOCKED");

  doorUnlocked = false;
  updateDashboard();
  Serial.println("Door Locked");
}

void unlockDoor()
{
  doorServo.write(90);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Door Status:");
  lcd.setCursor(0, 1);
  lcd.print("UNLOCKED");

  doorUnlocked = true;
  unlockTime = millis();

  updateDashboard();
  Serial.println("Door Unlocked");
}

BLYNK_WRITE(V0)
{
  int value = param.asInt();
  if(value == 1)
  {
    unlockDoor();
  }
  else
  {
    lockDoor();
  }
}

void checkWiFi()
{
  if(WiFi.status() != WL_CONNECTED)
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("WiFi Lost");
    lcd.setCursor(0,1);
    lcd.print("Reconnecting");
    WiFi.reconnect();
  }
}

void checkAutoLock()
{
  if(doorUnlocked)
  {
    unsigned long elapsed = millis() - unlockTime;

    if(elapsed > AUTO_LOCK_TIME)
    {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Auto Locking...");
      delay(1000);

      lockDoor();
      Blynk.virtualWrite(V0, 0);
    }
  }
}

void startupScreen()
{
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Smart Door");
  lcd.setCursor(0,1);
  lcd.print("Lock System");
  delay(2000);
}

void setup()
{
  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  lcd.init();
  lcd.backlight();

  startupScreen();

  doorServo.attach(SERVO_PIN);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Blynk Ready");
  delay(1500);

  lockDoor();

  timer.setInterval(5000L, checkWiFi);
  timer.setInterval(1000L, checkAutoLock); 
}

void loop()
{
  Blynk.run();
  timer.run();
}
