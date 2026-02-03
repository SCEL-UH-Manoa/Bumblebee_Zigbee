#include <SoftwareSerial.h>
#include <XBee.h>

//Relay is H-Pro-B

SoftwareSerial mySerial(3, 4);  // RX, TX
XBee xbee = XBee();

void setup() {
  mySerial.begin(9600);
  xbee.setSerial(mySerial);

  // Setup debug serial output
  Serial.begin(115200);
  Serial.println(F("Starting relay..."));
}

void loop() {
  // read the incoming data from the sender XBee
  if (xbee.readPacket(500)) {
    if (xbee.getResponse().getApiId() == ZB_RX_RESPONSE) {
      ZBRxResponse rx = ZBRxResponse();
      xbee.getResponse().getZBRxResponse(rx);
      uint8_t* data = rx.getData();
      uint8_t dataSize = rx.getDataLength();

      // print the received data to the serial monitor
      Serial.println(F("Received packet from sender XBee"));

      // Prepare the Zigbee Transmit Request API packet
      XBeeAddress64 addr64 = XBeeAddress64(0,0); //Sending to C-Pro, which is the Receiver
      ZBTxRequest tx = ZBTxRequest(addr64, data, dataSize);

      // And send it
      xbee.send(tx);
      Serial.println(F("Transmitted packet to destination XBee"));
    }
  }
}
