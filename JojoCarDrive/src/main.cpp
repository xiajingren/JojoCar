#include <Arduino.h>
#include "comm.h"
#include "drive.h"

void recv_biz_msg_cb(uint8_t content)
{
  Serial.print("Received message callback: ");
  Serial.println(content);

  drive_car_by_state(content);
}

void setup()
{
  Serial.begin(115200);

  communication_init();
  communication_register_recv_biz_msg_cb(recv_biz_msg_cb);
  while (!communication_paring())
  {
    delay(1000);
  }

  drive_init();
}

void loop()
{
}