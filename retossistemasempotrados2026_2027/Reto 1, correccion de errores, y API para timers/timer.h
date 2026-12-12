#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

// Códigos de error
enum {
    ERR_TIMER_OK = 0,
    ERR_TIMER_INVALID_ID,
    ERR_TIMER_NOT_CONFIGURED,
    ERR_TIMER_UNKNOWN
};

// Estructura del temporizador
typedef struct lpcTimer{
    uint8_t timer_id;
    uint8_t configured;
    uint32_t prescaler;
} lpc_timer;

// Funciones del temporizador
uint8_t timer_init(uint8_t timerId, uint32_t prescaler, lpc_timer* myTimer);

uint8_t timer_start(lpc_timer* myTimer);

uint8_t timer_stop(lpc_timer* myTimer);

uint8_t timer_reset(lpc_timer* myTimer);

uint8_t timer_clear_irq(lpc_timer* myTimer);
//Volver a poner a 0 el bit que recoge la interrupcion.

#endif