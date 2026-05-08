#include <WiFi.h>
#include <ESPping.h>
#include "lwip/etharp.h"
#include "lwip/ip4_addr.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define MAX_IP 10
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define MAX_DISPLAY_LINES 2
#define LINE_HEIGHT 10

#define buzzerPin 5 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const char* ssid = "...";
const char* password = "...";

IPAddress ipList[MAX_IP];
IPAddress previousIpList[MAX_IP];
uint8_t macList[MAX_IP][6];
int previousIpCount = 0;
int ipCount = 0;


void setup() {

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  Serial.begin(115200);

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.clearDisplay();
  display.setTextSize(1);      
  display.setTextColor(SSD1306_WHITE); 

  delay(1000);

  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  
}

void loop() {
 scanNetwork();
 displayDevices();
 for(int i=0; i<ipCount; i++){
    previousIpList[i] = ipList[i];
    }
  previousIpCount = ipCount;
 delay(1000);
}

void scanNetwork() {

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  String text = "Scanning...";
  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int x = (SCREEN_WIDTH - w) / 2;
  int y = (SCREEN_HEIGHT - h) / 2;

  display.setCursor(x, y);
  display.println(text);
  display.display();
  ipCount = 0;
  IPAddress baseIP = WiFi.localIP();

  delay(30);

  Serial.println("Scanning...\n");

  for (int i = 1; i < 16; i++) {
    IPAddress targetIP = baseIP;
    targetIP[3] = i;

    if (targetIP == WiFi.localIP()) continue;

    if (Ping.ping(targetIP, 3)) {

      if (isNew(targetIP)){
        Serial.println("New Device Detected!!  Buzzer: BZZZZZZZZZ");
        delay(50);
      }
      Serial.print("Device: ");
      Serial.println(targetIP);

      uint8_t mac[6];

      delay(10); // ARP cache için küçük delay

      if (!getMacFromIP(targetIP, mac)) {

        // ARP'yi zorla tetikle
        WiFiClient client;
        client.connect(targetIP, 80);
        client.stop();

        delay(10);
      }

      if (getMacFromIP(targetIP, mac)) {
        Serial.printf("MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
          mac[0], mac[1], mac[2],
          mac[3], mac[4], mac[5]);
          
          for (int j = 0; j < 6; j++) {
           macList[ipCount][j] = mac[j];
          }
      } else {
        Serial.println("MAC not found!");
       for (int j = 0; j < 6; j++) macList[ipCount][j] = 0;
      }

      ipList[ipCount] = targetIP;
      ipCount++;
    }

    if (ipCount >= MAX_IP) {
      Serial.println("MAX number of IP'S has been detected!");
      break;
    }

    delay(50);
  }
}

bool isNew(IPAddress ip) {
  bool isNewDevice = true;
  for(int i = 0; i < previousIpCount; i++){
    if(ip == previousIpList[i]){
      isNewDevice = false;
      break;
    }
  }
  return isNewDevice;
}

bool getMacFromIP(IPAddress ip, uint8_t *mac) {
    ip4_addr_t addr;
    addr.addr = (uint32_t)ip;

    struct eth_addr *eth_ret = NULL;
    const ip4_addr_t *ip_ret = NULL;

    if (etharp_find_addr(NULL, &addr, &eth_ret, &ip_ret) >= 0 && eth_ret != NULL) {
        memcpy(mac, eth_ret->addr, 6);
        return true;
    }
    return false;
}

void displayDevices() {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // HEADER SABİT
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("Device Count: ");
  display.println(ipCount);
  display.drawLine(0, 10, SCREEN_WIDTH, 10, SSD1306_WHITE); 
  display.display();         

  for(int i = 1; i <= ipCount; i++) {
    int idx = i - 1; // array index

    display.setCursor(50, 15);
    display.fillRect(50, 15, 30, 16, SSD1306_BLACK); 
    display.print("--" + String(i) + "--");
    display.display();

    int animX = 0;
    int animY = 25;
    int macY = 38;
    int newY = 50;
    int newX = 50;
    for(int dot = 1; dot <= 5; dot++) {
      display.setCursor(animX, animY);
      display.fillRect(0, animY, SCREEN_WIDTH, 16, SSD1306_BLACK);
      display.fillRect(0, macY, SCREEN_WIDTH, 16, SSD1306_BLACK);
      display.fillRect(newX, newY, SCREEN_WIDTH, 20, SSD1306_BLACK); 
      for(int d = 1; d <= dot; d++) {
        display.print(".");
      }
      display.display();
      delay(500);
    }

    display.setCursor(0, animY);
    display.fillRect(0, animY, SCREEN_WIDTH, 16, SSD1306_BLACK); 
    display.print(ipList[idx].toString());
    if(isNew(ipList[idx])){
      display.setCursor(newX, newY);
      display.print("NEW!!");
      newDeviceAlert();
    }
    display.setCursor(0, macY);
    String macStr = "";
    for (int j = 0; j < 6; j++) {
      if (j > 0) macStr += ":";
      if (macList[idx][j] < 16) macStr += "0"; 
      macStr += String(macList[idx][j], HEX);
    }
    display.print(macStr);
    display.display();
    delay(6000); 
  }
}

void newDeviceAlert() {
  for(int i = 0; i < 3; i++) {
    digitalWrite(buzzerPin, HIGH);
    delay(150);
    digitalWrite(buzzerPin, LOW);
    delay(150);
  }
}