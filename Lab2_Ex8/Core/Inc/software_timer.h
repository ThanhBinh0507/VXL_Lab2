/*
 * software_timer.h
 *
 *  Created on: Sep 29, 2025
 *      Author: ASUS
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define MAX_TIMER 3

extern int timer_counter[MAX_TIMER];
extern int timer_flag[MAX_TIMER];

void setTimer(int index, int duration);

void timerRun();

#endif /* INC_SOFTWARE_TIMER_H_ */
