#include <stdint.h>
#include "lpc2378.h"
#include "uart.h"
#include "timer.h"

volatile uint8_t flags;
lpc_timer myTimer1;

const char *uint8_tToString(uint8_t number)
{
    static char sNumber[3];
    if (number >= 100)
    {
        sNumber[0] = (number / 100) + '0';
        number %= 100;
        if (number >= 10)
            sNumber[1] = (number / 10) + '0';
        else
            sNumber[1] = '0';
        number %= 10;
        sNumber[2] = number + '0';
    }
    else if (number >= 10)
    {
        sNumber[0] = (number / 10) + '0';
        number %= 10;
        sNumber[1] = number + '0';
        sNumber[2] = 0;
    }
    else
    {
        sNumber[0] = number + '0';
        sNumber[1] = 0;
        sNumber[2] = 0;
    }

    return sNumber;
}

/* Required by startup.S */
void irq_handler_c(void)
{
    // EINT0 ??
    if (VICIRQStatus & (1u << 14))
    {
        flags |= (1u << 0);
        timer_reset(&myTimer1);
        EXTINT = (1u << 0);
    }
    // TIMER1 ??
    else if (VICIRQStatus & (1u << 5))
    {
        // es un match del canal 0?
        if (T1IR & (1u << 0))
        {
            flags |= (1u << 1);
            timer_clear_irq(&myTimer1);
        }
    }
}

/* Required by startup.S */
void fiq_handler_c(void)
{
    for (;;)
    {
    }
}

int main(void)
{
    PINSEL4 &= ~(0b1100001111111111111111);
    PINSEL4 |= (1u << 20);

    FIO2DIR0 |= 255u;
    FIO2DIR1 &= ~(1 << 2);

    PINMODE4 &= ~(3u << 20);

    lpc_uart myUart1;
    uint8_t err = uart_init(1, 9600, &myUart1);
    if (err == ERR_UART_OK)
    {
        FIO2SET0 = (1u << 0);
    }
    else if (err == ERR_UART_INVALID_UART)
    {
        FIO2SET0 = (1u << 1);
    }
    else if (err == ERR_UART_INVALID_BAUDS)
    {
        FIO2SET0 = (1u << 2);
    }
    else
        FIO2SET0 = (1u << 3);

    if (myUart1.configured)
        uart_print(&myUart1, "Reto 1, versión 2 (Timer1 + API)!\r\n");

    EXTMODE |= (1u << 0);
    EXTPOLAR &= ~(1u << 0);
    EXTINT = (1u << 0);
    VICIntSelect &= ~(1u << 14);

    // Configuración de Timer1 mediante la API (3999 -> 1 ms por tick, 5000 ms = 5 s)
    uint8_t timerErr = timer_init(1, 3999u, &myTimer1);
    if (timerErr != ERR_TIMER_OK && myUart1.configured)
    {
        uart_print(&myUart1, "Error al inicializar Timer1!\r\n");
    }

    flags = 0;
    uint8_t counter = 0;
    VICIntEnable |= (1u << 14);
    timer_start(&myTimer1);

    while (1)
    {
        PCON |= (1u << 0);
        if (flags)
        {
            if (flags & (1u << 0))
                uart_print(&myUart1, "botón pulsado!\r\n ");
            else if(flags & (1u<<1))
                uart_print(&myUart1, "tiempo expirado!\r\n ");
            counter++;
            FIO2CLR0 = ~counter;
            FIO2SET0 = counter;
            uart_print(&myUart1, "printing number: ");
            uart_print(&myUart1, uint8_tToString(counter));
            uart_print(&myUart1, "\r\n");
            flags = 0;
        }
    }
    return 0;
}