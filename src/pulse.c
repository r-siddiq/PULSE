// Rahim Siddiq
// 07/02/2024

#include "pulse.h"
#include "stdio.h"

void mark_start(PROCESS* p, SCHEDULER_STATS* stats, float time_started) {
  if (p == NULL || stats == NULL) {
    return;
  }
  if (p->time_remaining == p->duration) {
    stats->sum_of_response_time += (time_started - p->entry_time);
  }
  stats->num_processes_started++;
  p->restart_time = time_started;
}

void mark_end(PROCESS* p, SCHEDULER_STATS* stats, float time_completed) {
  if (p == NULL || stats == NULL) {
    return;
  }
  stats->num_processes_completed++;
  stats->sum_of_turnaround_times += (time_completed - p->entry_time);
  p->time_remaining = 0;
}

void finalize_stats(SCHEDULER_STATS* stats) {
  if (stats == NULL) {
    return;
  }
  if (stats->num_processes_completed > 0) {
    stats->average_turnaround_time = stats->sum_of_turnaround_times / stats->num_processes_completed;
  } else {
    stats->average_turnaround_time = 0.0;
  }
  if (stats->num_processes_started > 0) {
    stats->average_response_time = stats->sum_of_response_time / stats->num_processes_started;
  } else {
    stats->average_response_time = 0.0;
  }
}

int compare_priority(PROCESS p1, PROCESS p2) {
  return (int)p1.priority - (int)p2.priority;
}

PROCESS* fifo_process_selector(PROCESS_LIST* pl) {
  if (pl == NULL || pl->num_processes == 0) {
    return NULL;
  }
  PROCESS* earliest = pl->processes[0];
  for (int i = 1; i < pl->num_processes; i++) {
    if (pl->processes[i]->entry_time < earliest->entry_time) {
      earliest = pl->processes[i];
    }
  }
  return earliest;
}

PROCESS* rr_process_selector(PROCESS_LIST* pl) {
  PROCESS *p = NULL;
  static int last_index = -1;
  if (pl->num_processes > 0) {
    last_index = (last_index + 1) % pl->num_processes;
    p = pl->processes[last_index];
  }
  return p;
}

PROCESS* sjf_process_selector(PROCESS_LIST* pl) {
  PROCESS *p = NULL;
  if (pl->num_processes > 0) {
    p = pl->processes[0];
    for (int i = 1; i < pl->num_processes; i++) {
      if (pl->processes[i]->duration < p->duration) {
        p = pl->processes[i];
      }
    }
  }
  return p;
}

PROCESS* priority_process_selector(PROCESS_LIST* pl) {
  PROCESS *p = NULL;
  if (pl->num_processes > 0) {
    p = get_minimum(pl, compare_priority);
  }
  return p;
}

PROCESS* lifo_process_selector(PROCESS_LIST* pl) {
  if (pl == NULL || pl->num_processes == 0) return NULL;
  PROCESS *pick = pl->processes[0];
  for (int i = 1; i < pl->num_processes; i++) {
    PROCESS *cand = pl->processes[i];
    if (cand->entry_time > pick->entry_time) {
      pick = cand;
    }
  }
  return pick;
}

PROCESS* stcf_process_selector(PROCESS_LIST* pl) {
  PROCESS *p = NULL;
  if (pl->num_processes > 0) {
    p = pl->processes[0];
    for (int i = 1; i < pl->num_processes; i++) {
      if (pl->processes[i]->time_remaining < p->time_remaining) {
        p = pl->processes[i];
      }
    }
  }
  return p;
}