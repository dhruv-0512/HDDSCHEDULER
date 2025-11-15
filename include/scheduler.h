#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_REQUESTS 1000
#define CYLINDERS 5000
#define SAMPLE_FILE "disk_requests.txt"

typedef struct {
    int requests[MAX_REQUESTS];
    int count;
    int head_position;
} RequestQueue;

typedef struct {
    int total_seek_time;
    int total_operations;
    double average_seek_time;
    int max_seek_time;
    int min_seek_time;
} PerformanceMetrics;

void initialize_queue(RequestQueue *queue, int head_pos);
int load_requests_from_file(RequestQueue *queue, const char *filename);
void generate_random_requests(RequestQueue *queue, int num_requests);
void save_requests_to_file(RequestQueue *queue, const char *filename);

PerformanceMetrics fcfs_schedule(RequestQueue *queue);
PerformanceMetrics sstf_schedule(RequestQueue *queue);
PerformanceMetrics scan_schedule(RequestQueue *queue, int direction);

void print_metrics(const char *algorithm, PerformanceMetrics *metrics);
int compare_int(const void *a, const void *b);

#endif

