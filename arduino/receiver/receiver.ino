
#include <SPI.h>
#include <RF24.h>

RF24 radio(9, 10);

const byte address[6] = "00001";

const int FAN_RELAY = 4;
const int LIGHT_RELAY = 5;

// Most common relay modules are active LOW.
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

bool fanState = false;
bool lightState = false;

void setup() {
  Serial.begin(115200);

  digitalWrite(FAN_RELAY, RELAY_OFF);
  digitalWrite(LIGHT_RELAY, RELAY_OFF);

  pinMode(FAN_RELAY, OUTPUT);
  pinMode(LIGHT_RELAY, OUTPUT);

  if (!radio.begin()) {
    Serial.println("nRF24L01 initialization failed");
    while (1);
  }

  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(100);
  radio.setAutoAck(false);
  radio.disableDynamicPayloads();
  radio.setPayloadSize(1);
  radio.openReadingPipe(1, address);
  radio.startListening();

  Serial.println("Receiver ready");
}

void loop() {
  if (radio.available()) {
    char command;
    radio.read(&command, sizeof(command));

    Serial.print("Received command: ");
    Serial.println(command);

    if (command == 'F') {
      fanState = !fanState;
      digitalWrite(FAN_RELAY, fanState ? RELAY_ON : RELAY_OFF);
      Serial.println(fanState ? "Fan ON" : "Fan OFF");
    }
    else if (command == 'L') {
      lightState = !lightState;
      digitalWrite(LIGHT_RELAY, lightState ? RELAY_ON : RELAY_OFF);
      Serial.println(lightState ? "Light ON" : "Light OFF");
    }
    else {
      Serial.println("Unknown command");
    }
  }
}
