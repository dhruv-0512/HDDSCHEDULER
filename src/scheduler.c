#include "../include/scheduler.h"

void initialize_queue(RequestQueue *queue, int head_pos) {
    queue->count = 0;
    queue->head_position = head_pos;
    memset(queue->requests, 0, sizeof(queue->requests));
}

int load_requests_from_file(RequestQueue *queue, const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        return -1;
    }

    char buffer[4096];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);

    if (bytes_read < 0) {
        return -1;
    }

    buffer[bytes_read] = '\0';
    queue->count = 0;

    char *token = strtok(buffer, " \n\t,");
    while (token != NULL && queue->count < MAX_REQUESTS) {
        int value = atoi(token);
        if (value >= 0 && value < CYLINDERS) {
            queue->requests[queue->count++] = value;
        }
        token = strtok(NULL, " \n\t,");
    }

    return queue->count;
}

void generate_random_requests(RequestQueue *queue, int num_requests) {
    srand(time(NULL));
    queue->count = num_requests;

    for (int i = 0; i < num_requests; i++) {
        queue->requests[i] = rand() % CYLINDERS;
    }
}

void save_requests_to_file(RequestQueue *queue, const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        return;
    }

    char buffer[8192];
    int offset = 0;

    for (int i = 0; i < queue->count; i++) {
        offset += sprintf(buffer + offset, "%d ", queue->requests[i]);
        if (offset > 8000) {
            write(fd, buffer, offset);
            offset = 0;
        }
    }

    if (offset > 0) {
        write(fd, buffer, offset);
    }

    write(fd, "\n", 1);
    close(fd);
}

PerformanceMetrics fcfs_schedule(RequestQueue *queue) {
    PerformanceMetrics metrics = {0};
    int current_pos = queue->head_position;
    metrics.min_seek_time = CYLINDERS;
    metrics.max_seek_time = 0;

    for (int i = 0; i < queue->count; i++) {
        int seek = abs(queue->requests[i] - current_pos);
        metrics.total_seek_time += seek;
        metrics.total_operations++;

        if (seek > metrics.max_seek_time) {
            metrics.max_seek_time = seek;
        }
        if (seek < metrics.min_seek_time) {
            metrics.min_seek_time = seek;
        }

        current_pos = queue->requests[i];
    }

    if (metrics.total_operations > 0) {
        metrics.average_seek_time = (double)metrics.total_seek_time / metrics.total_operations;
    }

    return metrics;
}

PerformanceMetrics sstf_schedule(RequestQueue *queue) {
    PerformanceMetrics metrics = {0};
    int current_pos = queue->head_position;
    int visited[MAX_REQUESTS] = {0};
    metrics.min_seek_time = CYLINDERS;
    metrics.max_seek_time = 0;

    for (int i = 0; i < queue->count; i++) {
        int min_seek = CYLINDERS;
        int next_index = -1;

        for (int j = 0; j < queue->count; j++) {
            if (!visited[j]) {
                int seek = abs(queue->requests[j] - current_pos);
                if (seek < min_seek) {
                    min_seek = seek;
                    next_index = j;
                }
            }
        }

        if (next_index == -1) {
            break;
        }

        visited[next_index] = 1;
        metrics.total_seek_time += min_seek;
        metrics.total_operations++;

        if (min_seek > metrics.max_seek_time) {
            metrics.max_seek_time = min_seek;
        }
        if (min_seek < metrics.min_seek_time) {
            metrics.min_seek_time = min_seek;
        }

        current_pos = queue->requests[next_index];
    }

    if (metrics.total_operations > 0) {
        metrics.average_seek_time = (double)metrics.total_seek_time / metrics.total_operations;
    }

    return metrics;
}

PerformanceMetrics scan_schedule(RequestQueue *queue, int direction) {
    PerformanceMetrics metrics = {0};
    int sorted[MAX_REQUESTS];
    int count = 0;
    metrics.min_seek_time = CYLINDERS;
    metrics.max_seek_time = 0;

    for (int i = 0; i < queue->count; i++) {
        sorted[count++] = queue->requests[i];
    }

    qsort(sorted, count, sizeof(int), compare_int);

    int current_pos = queue->head_position;
    int start_idx = -1;

    if (direction == 1) {
        for (int i = 0; i < count; i++) {
            if (sorted[i] >= current_pos) {
                start_idx = i;
                break;
            }
        }

        if (start_idx == -1) {
            start_idx = count;
        }

        for (int i = start_idx; i < count; i++) {
            int seek = abs(sorted[i] - current_pos);
            metrics.total_seek_time += seek;
            metrics.total_operations++;
            if (seek > metrics.max_seek_time) metrics.max_seek_time = seek;
            if (seek < metrics.min_seek_time) metrics.min_seek_time = seek;
            current_pos = sorted[i];
        }

        if (start_idx > 0) {
            for (int i = start_idx - 1; i >= 0; i--) {
                int seek = abs(sorted[i] - current_pos);
                metrics.total_seek_time += seek;
                metrics.total_operations++;
                if (seek > metrics.max_seek_time) metrics.max_seek_time = seek;
                if (seek < metrics.min_seek_time) metrics.min_seek_time = seek;
                current_pos = sorted[i];
            }
        }
    } else {
        for (int i = count - 1; i >= 0; i--) {
            if (sorted[i] <= current_pos) {
                start_idx = i;
                break;
            }
        }

        if (start_idx == -1) {
            start_idx = 0;
        }

        for (int i = start_idx; i >= 0; i--) {
            int seek = abs(sorted[i] - current_pos);
            metrics.total_seek_time += seek;
            metrics.total_operations++;
            if (seek > metrics.max_seek_time) metrics.max_seek_time = seek;
            if (seek < metrics.min_seek_time) metrics.min_seek_time = seek;
            current_pos = sorted[i];
        }

        if (start_idx < count - 1) {
            for (int i = start_idx + 1; i < count; i++) {
                int seek = abs(sorted[i] - current_pos);
                metrics.total_seek_time += seek;
                metrics.total_operations++;
                if (seek > metrics.max_seek_time) metrics.max_seek_time = seek;
                if (seek < metrics.min_seek_time) metrics.min_seek_time = seek;
                current_pos = sorted[i];
            }
        }
    }

    if (metrics.total_operations > 0) {
        metrics.average_seek_time = (double)metrics.total_seek_time / metrics.total_operations;
    }

    return metrics;
}

void print_metrics(const char *algorithm, PerformanceMetrics *metrics) {
    printf("\n=== %s Algorithm ===\n", algorithm);
    printf("Total Seek Time: %d\n", metrics->total_seek_time);
    printf("Total Operations: %d\n", metrics->total_operations);
    printf("Average Seek Time: %.2f\n", metrics->average_seek_time);
    printf("Max Seek Time: %d\n", metrics->max_seek_time);
    printf("Min Seek Time: %d\n", metrics->min_seek_time);
    printf("------------------------\n");
}

int compare_int(const void *a, const void *b) {
    int int_a = *((int *)a);
    int int_b = *((int *)b);
    return int_a - int_b;
}

