
#include <Wire.h>
#include <MPU6050.h>
#include <SPI.h>
#include <RF24.h>

MPU6050 mpu;
RF24 radio(9, 10);

const byte address[6] = "00001";

const float TILT_THRESHOLD = 0.45;
const float RESET_THRESHOLD = 0.20;

bool gestureReady = true;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  mpu.initialize();
  mpu.setFullScaleAccelRange(MPU6050_ACCEL_FS_2);

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed");
    while (1);
  }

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
  radio.openWritingPipe(address);
  radio.stopListening();

  Serial.println("Transmitter ready");
}

void loop() {
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  float x = ax / 16384.0;

  if (gestureReady) {
    if (x > TILT_THRESHOLD) {
      char command = 'F';
      bool success = radio.write(&command, sizeof(command));

      Serial.print("Command: ");
      Serial.print(command);
      Serial.print(" | Transmission: ");
      Serial.println(success ? "SUCCESS" : "FAILED");
      gestureReady = false;
    }
    else if (x < -TILT_THRESHOLD) {
      char command = 'L';
      bool success = radio.write(&command, sizeof(command));

      Serial.print("Command: ");
      Serial.print(command);
      Serial.print(" | Transmission: ");
      Serial.println(success ? "SUCCESS" : "FAILED");
      gestureReady = false;
    }
  }

  if (abs(x) < RESET_THRESHOLD) {
    gestureReady = true;
  }

  delay(50);
}
