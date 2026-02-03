#include <XBee.h>
#include <SoftwareSerial.h>

//Sender XBee is the D-Pro

XBeeWithCallbacks xbee;

SoftwareSerial SoftSerial(2, 3); // RX, TX
#define DebugSerial Serial
#define XBeeSerial SoftSerial

void setup() {
  // Setup debug serial output
  DebugSerial.begin(115200);
  DebugSerial.println(F("Starting..."));
  
  // Setup XBee serial communication
  XBeeSerial.begin(9600);
  xbee.begin(XBeeSerial);
  delay(1);

  // Send a first packet right away
  sendPacket();
}

void sendPacket() {
    // Prepare the Zigbee Transmit Request API packet
    XBeeAddress64 addr64 = XBeeAddress64(0x0013A200,0x4125E59C); //Need to change this address according to the Xbee you using, found on XCTU (SH, SL)    
uint8_t payload[] = {"\n Solar Irradiance: 700 W/m^2 \n Pressure: 1013 hPa \n Temperature: 83 Degree \n Voltage: 3.1 V"}; //payload imitating real payload
    ZBTxRequest transReq = ZBTxRequest(addr64, payload, sizeof(payload)); //single sender, single relay node. Uncomment if this is what you want
    //ZBTxRequest transReq2 = ZBTxRequest(XBeeAddress64(0x0013A200,0x41287FF9), payload, sizeof(payload)); //uncomment for two branches
    // And send it
    uint8_t status = xbee.sendAndWait(transReq, 5000);
    if (status == 0) {
      DebugSerial.println(F("Succesfully sent packet"));
    } else {
      DebugSerial.print(F("Failed to send packet. Status: 0x"));
      DebugSerial.println(status, HEX);
    }
    //uint8_t status2 = xbee.sendAndWait(transReq2, 5000);
    //if (status == 0 && status2 == 0) {
     // DebugSerial.println(F("Succesfully sent packet"));
    //} else {
      //DebugSerial.print(F("Failed to send packet. Status: 0x"));
      //DebugSerial.println(status, HEX);
    //}
}

unsigned long last_tx_time = 0;

void loop() {
  // Check the serial port to see if there is a new packet available
  xbee.loop();

  // Send a packet every 10 seconds
  if (millis() - last_tx_time > 10000) {
    last_tx_time = millis();
    sendPacket();
  }
}
