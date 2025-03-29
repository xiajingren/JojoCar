#include "Arduino.h"
#include "comm.h"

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

  while (!communication_isPaired())
  {
    delay(1000);
  }
}

void loop()
{
  communication_send_biz_msg(random(10000));
  delay(20000);
}