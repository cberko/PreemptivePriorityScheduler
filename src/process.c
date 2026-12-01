#include "process.h"

#include <stdio.h>
#include <string.h>

// Execution time of each instruction of each process, ending with the 10 ms exit.
static const int P1[] = {90, 50, 90, 60, 70, 80, 40, 90, 60, 70, 80, 10};
static const int P2[] = {60, 80, 50, 40, 50, 40, 50, 40, 10};
static const int P3[] = {20, 30, 60, 50, 70, 80, 50, 20, 30, 10};
static const int P4[] = {30, 80, 50, 30, 80, 10};
static const int P5[] = {30, 80, 50, 30, 80, 80, 50, 30, 80, 50, 10};
static const int P6[] = {40, 30, 40, 50, 60, 50, 30, 40, 30, 40, 50, 60, 50, 30, 10};
static const int P7[] = {20, 90, 40, 50, 80, 10};
static const int P8[] = {80, 60, 70, 90, 10};
static const int P9[] = {50, 60, 30, 90, 30, 10};
static const int P10[] = {40, 70, 50, 50, 80, 50, 20, 70, 80, 10};

#define PROGRAM(name) {#name, name, sizeof(name) / sizeof(name[0])}

static const struct {
  const char *id;
  const int *instructions;
  int length;
} programs[] = {
    PROGRAM(P1), PROGRAM(P2), PROGRAM(P3), PROGRAM(P4), PROGRAM(P5),
    PROGRAM(P6), PROGRAM(P7), PROGRAM(P8), PROGRAM(P9), PROGRAM(P10),
};

static bool parseType(const char *name, ProcessType *type) {
  if (strcmp(name, "SILVER") == 0) *type = SILVER;
  else if (strcmp(name, "GOLD") == 0) *type = GOLD;
  else if (strcmp(name, "PLATINUM") == 0) *type = PLATINUM;
  else return false;
  return true;
}

bool initProcess(Process *p, const char *id, int priority, int arrivalTime, const char *type) {
  *p = (Process){.priority = priority, .arrivalTime = arrivalTime, .lastEnterTime = arrivalTime};
  if (!parseType(type, &p->type)) return false;

  for (size_t i = 0; i < sizeof(programs) / sizeof(programs[0]); i++) {
    if (strcmp(programs[i].id, id) == 0) {
      snprintf(p->id, sizeof(p->id), "%s", id);
      p->instructions = programs[i].instructions;
      p->totalInstructions = programs[i].length;
      for (int j = 0; j < p->totalInstructions; j++) {
        p->burstTime += p->instructions[j];
      }
      return true;
    }
  }
  return false;
}

bool isFinished(const Process *p) {
  return p->currentInstruction >= p->totalInstructions;
}

int runInstruction(Process *p) {
  return p->instructions[p->currentInstruction++];
}

int quantumOf(const Process *p) {
  return p->type == SILVER ? 80 : 120;
}

void upgradeIfNeeded(Process *p) {
  if (p->type == SILVER && p->quantaUsed == 3) {
    p->type = GOLD;
    p->quantaUsed = 0;
  } else if (p->type == GOLD && p->quantaUsed == 5) {
    p->type = PLATINUM;
    p->quantaUsed = 0;
  }
}
