#include <Arduino.h>
#include "comm.h"
#include "ctrl.h"

void recv_biz_msg_cb(uint8_t content)
{
  Serial.print("Received message callback: ");
  Serial.println(content);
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

  ctrl_init();
}

void loop()
{
  ctrl_loop();
}