#include "ready_queue.h"

#include <limits.h>
#include <stddef.h>
#include <string.h>

void addProcess(ReadyQueue *queue, Process *p) {
  queue->items[queue->size++] = p;
}

void removeProcess(ReadyQueue *queue, const Process *p) {
  int i = 0;
  while (i < queue->size && queue->items[i] != p) i++;
  if (i == queue->size) return;
  queue->size--;
  for (; i < queue->size; i++) {
    queue->items[i] = queue->items[i + 1];
  }
}

// Order: platinum first, then higher priority, then earlier in the queue, then lower id.
// Platinum processes keep their place by arrival time, the others by their last entry.
static bool runsBefore(const Process *a, const Process *b) {
  bool platinumA = a->type == PLATINUM, platinumB = b->type == PLATINUM;
  if (platinumA != platinumB) return platinumA;
  if (a->priority != b->priority) return a->priority > b->priority;
  int timeA = platinumA ? a->arrivalTime : a->lastEnterTime;
  int timeB = platinumB ? b->arrivalTime : b->lastEnterTime;
  if (timeA != timeB) return timeA < timeB;
  return strcmp(a->id, b->id) < 0;
}

Process *selectProcess(const ReadyQueue *queue, int currentTime) {
  Process *best = NULL;
  for (int i = 0; i < queue->size; i++) {
    Process *p = queue->items[i];
    if (p->lastEnterTime <= currentTime && (best == NULL || runsBefore(p, best))) {
      best = p;
    }
  }
  return best;
}

int earliestEnterTime(const ReadyQueue *queue) {
  int earliest = INT_MAX;
  for (int i = 0; i < queue->size; i++) {
    if (queue->items[i]->lastEnterTime < earliest) earliest = queue->items[i]->lastEnterTime;
  }
  return earliest;
}

bool shouldPreempt(const ReadyQueue *queue, const Process *running, int currentTime) {
  for (int i = 0; i < queue->size; i++) {
    const Process *p = queue->items[i];
    if (p->lastEnterTime <= currentTime && (p->type == PLATINUM || p->priority > running->priority)) {
      return true;
    }
  }
  return false;
}
