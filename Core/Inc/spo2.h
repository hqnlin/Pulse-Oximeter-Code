/*
 * spo2.h
 *
 *  Created on: Nov 27, 2025
 *      Author: xieha
 */

#ifndef INC_SPO2_H_
#define INC_SPO2_H_

#include "main.h"

// Number of samples to collect per LED
#define N_SAMPLES 512

// LED state
typedef enum { LED_RED, LED_IR } led_t;
extern volatile led_t current_led;

//test variables
extern volatile uint32_t adc1_count;
extern volatile uint32_t adc2_count;
extern volatile uint32_t tim2_irq_count;
extern volatile uint32_t tim3_irq_count;

// Sample buffers
extern uint16_t tia_red_buf[N_SAMPLES];
extern uint16_t tia_ir_buf[N_SAMPLES];
extern uint16_t vamp_red_buf[N_SAMPLES];
extern uint16_t vamp_ir_buf[N_SAMPLES];

extern volatile uint16_t idx_red;
extern volatile uint16_t idx_ir;

extern volatile uint16_t last_tia;     // <-- ADDED
extern volatile uint16_t last_vamp;    // <-- ADDED

extern volatile uint8_t spo2_ready;

// functions
void SpO2_Init(void);
float compute_dc(uint16_t *buf, int n);
float compute_ac(uint16_t *buf, int n);
float compute_spo2(float ACred, float DCred, float ACir, float DCir);

// callbacks used by HAL
void SpO2_ADC_Callback(ADC_HandleTypeDef *hadc);
void SpO2_PWM_Callback(TIM_HandleTypeDef *htim);

#endif /* INC_SPO2_H_ */
