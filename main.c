#include <stdint.h>

#define REG(addr) (*(volatile uint32_t *)(addr))

static void delay(void)
{
    for (volatile uint32_t i = 0; i < 3000; i++) { }
}

int main(void)
{
    REG(0x40023830) |= (1U << 0);            // GPIOA clock
    REG(0x40023840) |= (1U << 0);            // TIM2 clock

    REG(0x40020000) &= ~(3U << 10);
    REG(0x40020000) |=  (2U << 10);          // PA5 alternate function
    REG(0x40020020) &= ~(0xFU << 20);
    REG(0x40020020) |=  (1U << 20);          // PA5 = TIM2 channel 1

    REG(0x40000028) = 15;                    // prescaler: 1 MHz
    REG(0x4000002C) = 999;                   // period: 1 kHz PWM
    REG(0x40000018) = (6U << 4) | (1U << 3); // PWM mode 1
    REG(0x40000020) |= (1U << 0);            // enable channel 1
    REG(0x40000000) |= (1U << 0);            // start timer

    while (1)
    {
        for (int duty = 0; duty <= 999; duty++)
        {
            REG(0x40000034) = duty;          // brighter
            delay();
        }
        for (int duty = 999; duty >= 0; duty--)
        {
            REG(0x40000034) = duty;          // dimmer
            delay();
        }
    }
}
