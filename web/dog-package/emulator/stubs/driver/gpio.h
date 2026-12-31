#pragma once
#include <Arduino.h>
typedef int gpio_num_t;
inline void gpio_pulldown_en(gpio_num_t) { emu::pulldown=true; }
inline void gpio_pulldown_dis(gpio_num_t) { emu::pulldown=false; }
