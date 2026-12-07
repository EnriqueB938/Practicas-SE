#include <stdint.h>
#include "lpc2378.h"
#include "timer.h"

uint8_t timer_init(uint8_t timerId, uint32_t prescaler, lpc_timer* myTimer)
{
    uint8_t ret = ERR_TIMER_OK;

    if (myTimer == 0)
    {
        ret = ERR_TIMER_UNKNOWN;
    }
    else
    {
        myTimer->configured = 0;
        myTimer->timer_id = timerId;
        myTimer->prescaler = prescaler;

        if (myTimer->timer_id == 0)
        {
            PCLKSEL0 &= ~(1u << 3);
            PCLKSEL0 |= (1u << 2);

            T0TCR = 0u;
            T0PR = myTimer->prescaler;
            T0MR0 = 5000u;
            T0MCR = 3u;
            T0IR = 0xFFu;

            VICIntSelect &= ~(1u << 4);
            VICIntEnable |= (1u << 4);

            myTimer->configured = 1;
        }
        else if (myTimer->timer_id == 1)
        {
            PCLKSEL0 &= ~(1u << 5);
            PCLKSEL0 |= (1u << 4);

            T1TCR = 0u;
            T1PR = myTimer->prescaler;
            T1MR0 = 5000u;
            T1MCR = 3u;
            T1IR = 0xFFu;

            VICIntSelect &= ~(1u << 5);
            VICIntEnable |= (1u << 5);

            myTimer->configured = 1;
        }
        else
        {
            ret = ERR_TIMER_INVALID_ID;
        }
    }

    return ret;
}

uint8_t timer_start(lpc_timer* myTimer)
{
    uint8_t ret = ERR_TIMER_OK;

    if (myTimer == 0 || !myTimer->configured)
    {
        ret = ERR_TIMER_NOT_CONFIGURED;
    }
    else if (myTimer->timer_id == 0)
    {
        T0TCR = 1u;
    }
    else if (myTimer->timer_id == 1)
    {
        T1TCR = 1u;
    }
    else
    {
        ret = ERR_TIMER_INVALID_ID;
    }

    return ret;
}

uint8_t timer_stop(lpc_timer* myTimer)
{
    uint8_t ret = ERR_TIMER_OK;

    if (myTimer == 0 || !myTimer->configured)
    {
        ret = ERR_TIMER_NOT_CONFIGURED;
    }
    else if (myTimer->timer_id == 0)
    {
        T0TCR = 0u;
    }
    else if (myTimer->timer_id == 1)
    {
        T1TCR = 0u;
    }
    else
    {
        ret = ERR_TIMER_INVALID_ID;
    }

    return ret;
}

uint8_t timer_reset(lpc_timer* myTimer)
{
    uint8_t ret = ERR_TIMER_OK;

    if (myTimer == 0 || !myTimer->configured)
    {
        ret = ERR_TIMER_NOT_CONFIGURED;
    }
    else if (myTimer->timer_id == 0)
    {
        T0TC = 0u;
    }
    else if (myTimer->timer_id == 1)
    {
        T1TC = 0u;
    }
    else
    {
        ret = ERR_TIMER_INVALID_ID;
    }

    return ret;
}

uint8_t timer_clear_irq(lpc_timer* myTimer)
{
    uint8_t ret = ERR_TIMER_OK;

    if (myTimer == 0 || !myTimer->configured)
    {
        ret = ERR_TIMER_NOT_CONFIGURED;
    }
    else if (myTimer->timer_id == 0)
    {
        T0IR = (1u << 0);
    }
    else if (myTimer->timer_id == 1)
    {
        T1IR = (1u << 0);
    }
    else
    {
        ret = ERR_TIMER_INVALID_ID;
    }

    return ret;
}