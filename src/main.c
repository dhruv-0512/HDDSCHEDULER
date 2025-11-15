#include "../include/scheduler.h"

int main(int argc, char *argv[]) {
    RequestQueue queue;
    int head_position = 100;
    int num_requests = 100;
    int use_file = 0;

    if (argc > 1) {
        head_position = atoi(argv[1]);
        if (head_position < 0 || head_position >= CYLINDERS) {
            fprintf(stderr, "Invalid head position. Using default: 100\n");
            head_position = 100;
        }
    }

    if (argc > 2) {
        num_requests = atoi(argv[2]);
        if (num_requests <= 0 || num_requests > MAX_REQUESTS) {
            fprintf(stderr, "Invalid number of requests. Using default: 100\n");
            num_requests = 100;
        }
    }

    if (argc > 3 && strcmp(argv[3], "-f") == 0) {
        use_file = 1;
    }

    initialize_queue(&queue, head_position);

    if (use_file) {
        if (access(SAMPLE_FILE, F_OK) == 0) {
            if (load_requests_from_file(&queue, SAMPLE_FILE) < 0) {
                fprintf(stderr, "Failed to load requests from file. Generating random requests.\n");
                generate_random_requests(&queue, num_requests);
                save_requests_to_file(&queue, SAMPLE_FILE);
            }
        } else {
            generate_random_requests(&queue, num_requests);
            save_requests_to_file(&queue, SAMPLE_FILE);
        }
    } else {
        generate_random_requests(&queue, num_requests);
    }

    printf("HDD Disk Scheduler Simulation\n");
    printf("==============================\n");
    printf("Head Position: %d\n", head_position);
    printf("Number of Requests: %d\n", queue.count);
    printf("Total Cylinders: %d\n", CYLINDERS);
    printf("\n");

    PerformanceMetrics fcfs_metrics = fcfs_schedule(&queue);
    PerformanceMetrics sstf_metrics = sstf_schedule(&queue);
    PerformanceMetrics scan_up_metrics = scan_schedule(&queue, 1);
    PerformanceMetrics scan_down_metrics = scan_schedule(&queue, 0);

    print_metrics("FCFS", &fcfs_metrics);
    print_metrics("SSTF", &sstf_metrics);
    print_metrics("SCAN (Up)", &scan_up_metrics);
    print_metrics("SCAN (Down)", &scan_down_metrics);

    printf("\n=== Performance Comparison ===\n");
    printf("Algorithm          | Total Seek | Avg Seek\n");
    printf("-------------------|------------|----------\n");
    printf("FCFS               | %10d | %8.2f\n", fcfs_metrics.total_seek_time, fcfs_metrics.average_seek_time);
    printf("SSTF               | %10d | %8.2f\n", sstf_metrics.total_seek_time, sstf_metrics.average_seek_time);
    printf("SCAN (Up)          | %10d | %8.2f\n", scan_up_metrics.total_seek_time, scan_up_metrics.average_seek_time);
    printf("SCAN (Down)        | %10d | %8.2f\n", scan_down_metrics.total_seek_time, scan_down_metrics.average_seek_time);

    int best_total = fcfs_metrics.total_seek_time;
    const char *best_alg = "FCFS";

    if (sstf_metrics.total_seek_time < best_total) {
        best_total = sstf_metrics.total_seek_time;
        best_alg = "SSTF";
    }
    if (scan_up_metrics.total_seek_time < best_total) {
        best_total = scan_up_metrics.total_seek_time;
        best_alg = "SCAN (Up)";
    }
    if (scan_down_metrics.total_seek_time < best_total) {
        best_total = scan_down_metrics.total_seek_time;
        best_alg = "SCAN (Down)";
    }

    printf("\nBest Algorithm: %s (Total Seek Time: %d)\n", best_alg, best_total);

    return 0;
}

