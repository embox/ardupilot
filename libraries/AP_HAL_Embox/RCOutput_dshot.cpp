/*
  DShot support for AP_HAL_Embox.
*/
#include "RCOutput.h"
#include <AP_HAL/AP_HAL.h>
#include <AP_Math/AP_Math.h>
#include <cstdint>
#include <cstdio>
#include <drivers/motor.h>

using namespace Embox;

extern const AP_HAL::HAL& hal;

/*
  build a 16 bit dshot packet from an 11 bit throttle/command value:
  11 bits value, 1 bit telemetry request, 4 bit checksum
*/
uint16_t RCOutput::create_dshot_packet(uint16_t value, bool telem_request) {
  uint16_t packet = (value << 1);

  if (telem_request) {
    packet |= 1;
  }

  uint16_t csum = 0;
  uint16_t csum_data = packet;
  for (uint8_t i = 0; i < 3; i++) {
    csum ^= csum_data;
    csum_data >>= 4;
  }
  csum &= 0xf;

  return (packet << 4) | csum;
}

int RCOutput::dshot_set_mode(uint8_t chan, uint16_t mode) {
  struct motor_dev *motor;
  struct motor_conf conf;

  motor = motor_dev_by_pwm(channels[chan].group->dev, channels[chan].local_idx);
  if (!motor) {
    return -1;
  }
  switch(mode) {
    case AP_HAL::RCOutput::MODE_PWM_DSHOT1200:
      conf.mc_type = MOTOR_TYPE_DSHOT1200;
      break;
    case AP_HAL::RCOutput::MODE_PWM_DSHOT600:
      conf.mc_type = MOTOR_TYPE_DSHOT600;
      break;
    case AP_HAL::RCOutput::MODE_PWM_DSHOT300:
      conf.mc_type = MOTOR_TYPE_DSHOT300;
      break;
        case AP_HAL::RCOutput::MODE_PWM_DSHOT150:
      conf.mc_type = MOTOR_TYPE_DSHOT150;
      break;
    default:
      return -1;
  }

  motor_conf(motor, &conf);

  return 0;
}

/*
  encode period_us (as passed to write(), 1000-2000 like a normal PWM pulse)
  into a dshot packet and log it. No hardware transmission yet.
*/
void RCOutput::dshot_write(uint8_t chan, uint16_t period_us) {
  uint16_t value = 0;
  struct motor_msg msg = {0};
  struct motor_dev *motor_dev;
  bool armed = hal.util->get_soft_armed();

  if (period_us != 0 && armed) {
    uint16_t pwm = constrain_int16(period_us, 1000, 2000);
    value = MIN(2 * (pwm - 1000), 1999);
    // dshot values are from 48 to 2047, 0 means off
    value += DSHOT_ZERO_THROTTLE;
  }

  const uint16_t frame = create_dshot_packet(value, false);

  motor_dev = motor_dev_by_pwm(channels[chan].group->dev, channels[chan].local_idx);
  msg.mm_buf = (void *)&frame;
  msg.mm_len = 2;

  motor_send_msg(motor_dev, &msg);

#if 0
  char bits[17];
  for (int8_t b = 15; b >= 0; b--) {
    bits[15 - b] = ((packet >> b) & 1) ? '1' : '0';
  }
  bits[16] = '\0';

  printf("[DSHOT] ch=%u period_us=%u value=%u packet=0x%04x bits=%s\n", chan,
         period_us, value, packet, bits);
#endif
}
