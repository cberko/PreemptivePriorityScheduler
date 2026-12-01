#ifndef READY_QUEUE_H
#define READY_QUEUE_H

#include "process.h"

#define MAX_PROCESSES 1000

// Processes that are waiting, including those that have not arrived yet.
typedef struct {
  Process *items[MAX_PROCESSES];
  int size;
} ReadyQueue;

void addProcess(ReadyQueue *queue, Process *p);
void removeProcess(ReadyQueue *queue, const Process *p);

// Returns the process to run now, or NULL if none has arrived yet.
Process *selectProcess(const ReadyQueue *queue, int currentTime);

// Returns the earliest time at which a process entered or will enter the queue.
int earliestEnterTime(const ReadyQueue *queue);

// Returns whether a waiting process should take the CPU from the running one.
bool shouldPreempt(const ReadyQueue *queue, const Process *running, int currentTime);

#endif
