#ifndef INC_HEART_RATE_H_
#define INC_HEART_RATE_H_

#include <stdint.h>

void  HeartRate_Init(void);
float HeartRate_Compute(uint16_t *buf, int n);

#endif /* INC_HEART_RATE_H_ */
