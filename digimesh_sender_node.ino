#include <XBee.h>
#include <SoftwareSerial.h>


// DigiMesh sender node
SoftwareSerial SoftSerial(2, 3);  // RX, TX
XBee xbee = XBee();


void setup() {
  Serial.begin(115200);
  SoftSerial.begin(9600);
  xbee.setSerial(SoftSerial);

  Serial.println(F("Starting DigiMesh sender..."));
  delay(5000);  // Allow DigiMesh network to stabilize
  Serial.println(F("DigiMesh sender ready."));
}
 
void loop() {
  const char payload[] = "hop:0|Solar Irradiance:700W/m2|Temp:83F|Voltage:3.1V";

  XBeeAddress64 dest(0x0013A200, 0x425F0370);  // broadcast
  Tx64Request tx = Tx64Request(dest, (uint8_t*)payload, strlen(payload));

  xbee.send(tx);

  if (xbee.readPacket(5000)) {
    if (xbee.getResponse().getApiId() == TX_STATUS_RESPONSE) {
      TxStatusResponse txStatus;
      xbee.getResponse().getTxStatusResponse(txStatus);
      if (txStatus.getStatus() == SUCCESS) {
        Serial.println(F("Packet sent successfully."));
      } else {
        Serial.print(F("TX failed. Status: "));
        Serial.println(txStatus.getStatus(), HEX);
      }
    }
  } else {
    Serial.println(F("No TX status response."));
  }

  delay(10000);  // every 10 seconds
}


