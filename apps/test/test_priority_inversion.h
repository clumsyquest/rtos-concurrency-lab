#include "zephyr/kernel.h"

#ifndef TEST_PRIORITY_INVERSION_H
#define TEST_PRIORITY_INVERSION_H



extern struct k_sem sem_taken;


void test_low(void );

void test_high(void );

void test_medium(void );

#endif
