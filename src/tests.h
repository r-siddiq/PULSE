#ifndef TESTS_H
#define TESTS_H


#include "process_scheduling.h"
#include "pulse.h"

void test_2proc_0entry_0entry(SCHEDULER_PARAMS params, SCHEDULER_STATS* stats);
void test_2proc_0entry_1entry(SCHEDULER_PARAMS params, SCHEDULER_STATS* stats);

void test_5proc(SCHEDULER_PARAMS params, SCHEDULER_STATS* stats);

#endif //TESTS_H
