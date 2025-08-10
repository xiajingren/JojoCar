#include <Arduino.h>
#include "comm.h"
#include "drive.h"

#define LED_PIN D0

void recv_biz_msg_cb(uint8_t content)
{
  Serial.print("Received message callback: ");
  Serial.println(content);

  drive_car_by_state(content);
}

void setup()
{
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  communication_init();
  communication_register_recv_biz_msg_cb(recv_biz_msg_cb);
  while (!communication_paring())
  {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(1000);
  }

  drive_init();

  digitalWrite(LED_PIN, LOW);
}

void loop()
{
}