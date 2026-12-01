//
// Created by Ceylanberk Tola on 8.01.2024.
//
#include <stdio.h>

#include "scheduler.h"

// Reads "id priority arrivalTime type" lines. Returns the number of processes, or -1 on error.
static int readProcesses(const char *path, Process *processes) {
  FILE *file = fopen(path, "r");
  if (file == NULL) {
    perror(path);
    return -1;
  }
  int count = 0;
  char id[5], type[10];
  int priority, arrivalTime;
  while (count < MAX_PROCESSES &&
         fscanf(file, "%4s %d %d %9s", id, &priority, &arrivalTime, type) == 4) {
    if (!initProcess(&processes[count], id, priority, arrivalTime, type)) {
      fprintf(stderr, "Unknown process: %s %s\n", id, type);
      fclose(file);
      return -1;
    }
    count++;
  }
  fclose(file);
  return count;
}

static void printAverage(int total, int count) {
  if (total % count == 0) printf("%d\n", total / count);
  else printf("%.1f\n", (float)total / count);
}

int main(int argc, char **argv) {
  static Process processes[MAX_PROCESSES];
  static ReadyQueue queue;

  int count = readProcesses(argc > 1 ? argv[1] : "definition.txt", processes);
  if (count < 0) return 1;
  if (count == 0) {
    fprintf(stderr, "No processes defined\n");
    return 1;
  }
  for (int i = 0; i < count; i++) addProcess(&queue, &processes[i]);
  runScheduler(&queue);

  int totalWaiting = 0, totalTurnaround = 0;
  for (int i = 0; i < count; i++) {
    totalWaiting += processes[i].waitingTime;
    totalTurnaround += processes[i].turnaroundTime;
  }
  printAverage(totalWaiting, count);
  printAverage(totalTurnaround, count);
  return 0;
}
