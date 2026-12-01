#ifndef PROCESS_H
#define PROCESS_H

#include <stdbool.h>

typedef enum { SILVER, GOLD, PLATINUM } ProcessType;

typedef struct {
  char id[5];
  int priority;
  int arrivalTime;
  ProcessType type;
  const int *instructions; // execution time of each instruction
  int totalInstructions;
  int currentInstruction;
  int quantaUsed;    // time slices used since the last upgrade
  int burstTime;     // total execution time
  int lastEnterTime; // last time it entered the ready queue
  int turnaroundTime;
  int waitingTime;
} Process;

// Fills in a process. Returns false if the id or the type is unknown.
bool initProcess(Process *p, const char *id, int priority, int arrivalTime, const char *type);

bool isFinished(const Process *p);

// Runs the next instruction and returns how long it took.
int runInstruction(Process *p);

// Time slice of a process. Platinum processes are never sliced.
int quantumOf(const Process *p);

// Upgrades SILVER to GOLD after 3 time slices, and GOLD to PLATINUM after 5.
void upgradeIfNeeded(Process *p);

#endif
