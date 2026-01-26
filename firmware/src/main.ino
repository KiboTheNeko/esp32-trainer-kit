/* ============================================================
   ESP32 TRAINER KIT – MINI FIRMWARE / OS
   Display : OLED 128x64 + LCD 16x2
   WiFi    : Raw TCP Client
   Wireless: ESP-NOW (ESP32 Core 3.x FIXED)
   Target  : ESP32 Dev Kit V1
   ============================================================ */

#include <Wire.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <esp_now.h>
#include <Adafruit_SSD1306.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

/* ===================== PIN MAP ===================== */
#define SDA_PIN 21
#define SCL_PIN 22

#define BTN_UP     32
#define BTN_DOWN   33
#define BTN_RIGHT  19
#define BTN_LEFT   26

#define DHT_PIN     4
#define TRIG_PIN   27
#define ECHO_PIN   14
#define POT_PIN    34
#define DAC_PIN    25

#define SR_DATA    23
#define SR_CLK     18
#define SR_LATCH    5

#define ENA_PIN    12
#define IN1_PIN    13
#define IN2_PIN    15

#define SCREEN_W 128
#define SCREEN_H 64
#define DHT_TYPE DHT11

/* ===================== NETWORK ===================== */
const char* WIFI_SSID = "YOUR_SSID"; 
const char* WIFI_PASS = "YOUR_PASS";
const char* TCP_SERVER_IP = "192.168.1.100";
const uint16_t TCP_SERVER_PORT = 9000;

/* ESP8266 joystick MAC */
uint8_t esp8266Mac[] = {0x30,0xC6,0xF7,0x05,0x9F,0x30};

/* ===================== OBJECTS ===================== */
Adafruit_SSD1306 oled(SCREEN_W, SCREEN_H, &Wire, -1);
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHT_PIN, DHT_TYPE);

/* ===================== MENU STATE ===================== */
int menuIndex = 0;
bool lastU=1,lastD=1,lastR=1;

/* ===================== BUTTON EDGE ===================== */
bool pressed(int pin,bool &l){
  bool s=digitalRead(pin);
  if(!s && l){ l=0; return true; }
  if(s) l=1;
  return false;
}

/* ===================== UTIL ===================== */
void shiftOutByte(uint8_t v){
  digitalWrite(SR_LATCH,LOW);
  shiftOut(SR_DATA,SR_CLK,MSBFIRST,v);
  digitalWrite(SR_LATCH,HIGH);
}

void stopWiFi(){
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}

/* ===================== FEATURE DECL ===================== */
void featDHT_TCP();
void featUltrasonic();
void featMotorPWM();
void featDAC();
void featESPNow();

/* ===================== FEATURE TABLE ===================== */
typedef void(*fn)();
struct Feature{ const char* name; fn run; };

Feature features[]={
  {"DHT11 + TCP",featDHT_TCP},
  {"Ultrasonic LEDs",featUltrasonic},
  {"Motor PWM",featMotorPWM},
  {"DAC Waveform",featDAC},
  {"ESP-NOW Joystick",featESPNow}
};
const int FC = sizeof(features)/sizeof(features[0]);

/* ===================== MENU DRAW ===================== */
void drawMenu(){
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0,0);

  oled.println("ESP32 TRAINER KIT");
  oled.drawLine(0,10,127,10,SSD1306_WHITE);

  for(int i=0;i<FC;i++){
    oled.setCursor(0,12+i*10);
    oled.print(i==menuIndex ? "> " : "  ");
    oled.println(features[i].name);
  }
  oled.display();
}

/* ===================== SETUP ===================== */
void setup(){
  Serial.begin(115200);
  Serial.println("[BOOT] ESP32 Trainer");

  pinMode(BTN_UP,INPUT_PULLUP);
  pinMode(BTN_DOWN,INPUT_PULLUP);
  pinMode(BTN_RIGHT,INPUT_PULLUP);
  pinMode(BTN_LEFT,INPUT_PULLUP);

  pinMode(SR_DATA,OUTPUT);
  pinMode(SR_CLK,OUTPUT);
  pinMode(SR_LATCH,OUTPUT);

  Wire.begin(SDA_PIN,SCL_PIN);
  oled.begin(SSD1306_SWITCHCAPVCC,0x3C);
  lcd.init(); lcd.backlight();

  drawMenu();
}

/* ===================== LOOP ===================== */
void loop(){
  if(pressed(BTN_UP,lastU)){
    menuIndex=(menuIndex-1+FC)%FC;
    drawMenu();
  }
  if(pressed(BTN_DOWN,lastD)){
    menuIndex=(menuIndex+1)%FC;
    drawMenu();
  }
  if(pressed(BTN_RIGHT,lastR)){
    features[menuIndex].run();
    drawMenu();
  }
  delay(60);
}

/* =====================================================
   FEATURE 1: DHT11 + RAW TCP
   ===================================================== */
void featDHT_TCP(){
  dht.begin();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID,WIFI_PASS);

  lcd.clear(); lcd.print("DHT + TCP");

  unsigned long t0=millis();
  while(WiFi.status()!=WL_CONNECTED && millis()-t0<5000) delay(100);

  while(digitalRead(BTN_LEFT)){
    float t=dht.readTemperature();
    float h=dht.readHumidity();

    if(!isnan(t)){
      lcd.setCursor(0,1);
      lcd.printf("T%.1f H%.1f ",t,h);

      WiFiClient c;
      if(c.connect(TCP_SERVER_IP,TCP_SERVER_PORT)){
        c.printf("T=%.1f,H=%.1f\n",t,h);
        c.stop();
      }
    }
    delay(2000);
  }
  stopWiFi();
}

/* =====================================================
   FEATURE 2: Ultrasonic + LEDs
   ===================================================== */
void featUltrasonic(){
  pinMode(TRIG_PIN,OUTPUT);
  pinMode(ECHO_PIN,INPUT);
  lcd.clear(); lcd.print("Ultrasonic");

  while(digitalRead(BTN_LEFT)){
    digitalWrite(TRIG_PIN,LOW); delayMicroseconds(2);
    digitalWrite(TRIG_PIN,HIGH); delayMicroseconds(10);
    digitalWrite(TRIG_PIN,LOW);

    long d=pulseIn(ECHO_PIN,HIGH,30000)/58;
    int l=map(constrain(d,0,200),0,200,8,0);
    shiftOutByte(l?0xFF<<(8-l):0);

    lcd.setCursor(0,1);
    lcd.printf("%ld cm   ",d);
    delay(200);
  }
  shiftOutByte(0);
}

/* =====================================================
   FEATURE 3: Motor PWM
   ===================================================== */
void featMotorPWM(){
  pinMode(IN1_PIN,OUTPUT);
  pinMode(IN2_PIN,OUTPUT);
  ledcAttach(ENA_PIN,5000,8);

  lcd.clear(); lcd.print("Motor PWM");

  while(digitalRead(BTN_LEFT)){
    int sp=map(analogRead(POT_PIN),0,4095,0,255);
    digitalWrite(IN1_PIN,HIGH);
    digitalWrite(IN2_PIN,LOW);
    ledcWrite(ENA_PIN,sp);

    lcd.setCursor(0,1);
    lcd.printf("Speed:%d ",sp);
    delay(100);
  }
  ledcWrite(ENA_PIN,0);
  ledcDetach(ENA_PIN);
}

/* =====================================================
   FEATURE 4: DAC Waveform
   ===================================================== */
void featDAC(){
  bool square=true;
  lcd.clear(); lcd.print("DAC Output");

  while(digitalRead(BTN_LEFT)){
    if(pressed(BTN_RIGHT,lastR)) square=!square;

    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);
    oled.setCursor(0,0);
    oled.println(square?"Square":"Triangle");

    for(int i=0;i<128;i++){
      int v=square?(i<64?255:0):(i<64?i*4:(127-i)*4);
      dacWrite(DAC_PIN,v);
      oled.drawPixel(i,32-(v>>4),SSD1306_WHITE);
      delayMicroseconds(150);
    }
    oled.display();
  }
  dacWrite(DAC_PIN,0);
}

/* =====================================================
   FEATURE 5: ESP-NOW Joystick
   ===================================================== */
typedef struct{
  int x;
  bool btn;
} JoyData;

JoyData joy={512,false};

void onRecv(const esp_now_recv_info_t* info,
            const uint8_t* data,
            int len){
  if(len==sizeof(JoyData)){
    memcpy(&joy,data,sizeof(JoyData));
  }
}

void featESPNow(){
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onRecv);

  esp_now_peer_info_t p={};
  memcpy(p.peer_addr,esp8266Mac,6);
  p.channel=0;
  p.encrypt=false;
  esp_now_add_peer(&p);

  pinMode(IN1_PIN,OUTPUT);
  pinMode(IN2_PIN,OUTPUT);
  ledcAttach(ENA_PIN,5000,8);

  lcd.clear(); lcd.print("ESP-NOW Ctrl");

  while(digitalRead(BTN_LEFT)){
    int sp=map(joy.x,0,1023,0,255);
    digitalWrite(IN1_PIN,joy.btn);
    digitalWrite(IN2_PIN,!joy.btn);
    ledcWrite(ENA_PIN,sp);

    lcd.setCursor(0,1);
    lcd.printf("S:%d B:%d ",sp,joy.btn);
    delay(50);
  }

  ledcDetach(ENA_PIN);
  esp_now_deinit();
}

