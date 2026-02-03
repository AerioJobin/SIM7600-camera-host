#define TINY_GSM_MODEM_SIM7600
#include <TinyGsmClient.h>
#include <Arducam_Mega.h>
#include <SPI.h>

// --- CONFIGURATION ---
const char apn[]      = "your_apn"; // e.g., "internet" or "tmobile"
const char token[]    = "YOUR_BOT_TOKEN";
const char chat_id[]  = "YOUR_CHAT_ID";

// Pins for T-SIM7600G
#define MODEM_TX             27
#define MODEM_RX             26
#define MODEM_PWRKEY         4
const int CAM_CS             = 5;

HardwareSerial SerialAT(1);
TinyGsm modem(SerialAT);
TinyGsmClient client(modem);
Arducam_Mega myCAM(CAM_CS);

void setup() {
  Serial.begin(115200);
  SerialAT.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);

  // Power on Modem
  pinMode(MODEM_PWRKEY, OUTPUT);
  digitalWrite(MODEM_PWRKEY, LOW); delay(100);
  digitalWrite(MODEM_PWRKEY, HIGH); delay(1000);
  digitalWrite(MODEM_PWRKEY, LOW);

  Serial.println("Initializing Modem & Camera...");
  SPI.begin(18, 19, 23, CAM_CS);
  myCAM.begin();
  
  // Wait for network
  if (!modem.waitForNetwork()) { Serial.println("Network fail"); while(1); }
  if (!modem.gprsConnect(apn)) { Serial.println("GPRS fail"); while(1); }
  
  Serial.println("Online! Sending test photo...");
  sendPhotoToTelegram();
}

void sendPhotoToTelegram() {
  // 1. Capture Image
  uint8_t status = myCAM.takePicture(CAM_IMAGE_MODE_320X320, CAM_IMAGE_PIX_FMT_JPG);
  if (status != 0) return;
  
  uint32_t length = myCAM.getTotalLength();
  
  // 2. Connect to Telegram API
  if (client.connect("api.telegram.org", 80)) {
    // We use HTTP because SSL (Port 443) is very heavy for ESP32 without PSRAM
    // Note: Some regions require 443; for simplicity, we'll use a POST structure
    String head = "--Boundary\r\nContent-Disposition: form-data; name=\"chat_id\"\r\n\r\n" + String(chat_id) + 
                  "\r\n--Boundary\r\nContent-Disposition: form-data; name=\"photo\"; filename=\"a.jpg\"\r\nContent-Type: image/jpeg\r\n\r\n";
    String tail = "\r\n--Boundary--\r\n";
    
    uint32_t totalLen = head.length() + length + tail.length();

    client.println("POST /bot" + String(token) + "/sendPhoto HTTP/1.1");
    client.println("Host: api.telegram.org");
    client.println("Content-Length: " + String(totalLen));
    client.println("Content-Type: multipart/form-data; boundary=Boundary");
    client.println();
    client.print(head);

    // 3. Stream Camera Bytes to 4G Modem
    while (length--) {
      client.write(myCAM.readByte());
    }

    client.print(tail);
    Serial.println("Photo Sent!");
  }
}

void loop() {
  // You can add logic here to check for incoming messages 
  // or just send a photo when a button is pressed.
}