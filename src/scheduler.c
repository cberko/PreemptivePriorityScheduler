#include "scheduler.h"

#include <stddef.h>

#define CONTEXT_SWITCH_TIME 10

// Runs a process until it finishes, is preempted or uses up its time slice.
// Returns the time at which it stops.
static int runProcess(Process *p, const ReadyQueue *queue, int currentTime) {
  int start = currentTime;
  while (!isFinished(p)) {
    currentTime += runInstruction(p);
    if (p->type == PLATINUM) continue; // platinum processes run to the end
    if (currentTime - start >= quantumOf(p) || shouldPreempt(queue, p, currentTime)) break;
  }
  return currentTime;
}

void runScheduler(ReadyQueue *queue) {
  int currentTime = 0;
  const Process *previous = NULL; // process holding the CPU, if it has not finished
  while (queue->size > 0) {
    Process *p = selectProcess(queue, currentTime);
    if (p == NULL) {
      currentTime = earliestEnterTime(queue); // the CPU is idle until the next arrival
      continue;
    }
    if (p != previous) currentTime += CONTEXT_SWITCH_TIME;
    removeProcess(queue, p);
    currentTime = runProcess(p, queue, currentTime);

    if (isFinished(p)) {
      p->turnaroundTime = currentTime - p->arrivalTime;
      p->waitingTime = p->turnaroundTime - p->burstTime;
      previous = NULL;
    } else {
      p->quantaUsed++;
      p->lastEnterTime = currentTime;
      upgradeIfNeeded(p);
      addProcess(queue, p);
      previous = p;
    }
  }
}
