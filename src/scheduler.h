#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "ready_queue.h"

// Runs all processes in the queue, filling in their waiting and turnaround times.
void runScheduler(ReadyQueue *queue);

#endif
