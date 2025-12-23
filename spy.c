#define _XOPEN_SOURCE 500
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/stat.h>
#include <time.h>
//4df630
#define TARGET_OFFSET 0x4eba00
#define THRESHOLD 100
#define MONITORING_INTERVAL 10
#define LOG_FILE "access_log.csv"

//clear the cache line containing the given address
static inline void flush(void *adrs) { 
    asm volatile ("clflush 0(%0)" : : "r" (adrs) : "memory");
}

//how long does it take to access the given address
static inline uint64_t measure_latency(void *adrs) {
    uint64_t time;
    asm volatile (
        "mfence\nlfence\n" //force execution of previous instructions
        "rdtsc\n" //read time stamp counter
        "mov %%rax, %%rdi\n"
        "mov (%1), %%r8\n" //memory access to time
        "lfence\n" //force execution of memory access
        "rdtsc\n" //read time stamp counter again
        "sub %%rdi, %%rax\n" //calculate difference
        : "=a" (time) : "c" (adrs) : "%rdi", "%rdx", "%r8"
    );
    return time;
}

int main(int argc, char **argv) {
    const char *lib_path = "/home/talya/Desktop/RAG_Project/venv/lib/python3.12/site-packages/faiss/_swigfaiss.abi3.so";
    //open and map the shared library
    int fd = open(lib_path, O_RDONLY);
    if (fd < 0) { 
        perror("open"); 
        return 1; 
    }

    struct stat st;
    fstat(fd, &st);
    void *map_base = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (map_base == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }
    
    void *target = (char *)map_base + TARGET_OFFSET;

    //setup data logging
    FILE *log_file = fopen(LOG_FILE, "w");
    if (!log_file) {
        perror("failed to create log file");
        return 1;
    }
    fprintf(log_file, "Timestamp,Latency\n");

    printf("monitoring FAISS at: %p\n", target);
    printf("target function: IndexFlat::search\n");
    printf("threshold: %d\n", THRESHOLD);
    printf("data will be logged to: %s\n", LOG_FILE);
    printf("-Press Ctrl+C to stop-\n");

    while (1) {
        //clear cache and measure latency
        flush(target);
        // usleep(MONITORING_INTERVAL);
        uint64_t latency = measure_latency(target);

        if (latency < THRESHOLD) {
            //get current timestamp for the graph
            struct timespec ts;
            clock_gettime(CLOCK_MONOTONIC, &ts);
            double time_sec = ts.tv_sec + ts.tv_nsec / 1e9;
            printf("ALERT: search query detected! (latency: %lu)\n", latency);
            fprintf(log_file,"%.4f,%lu\n", time_sec, latency);
            fflush(log_file); //force write to disk

            usleep(1000); //cooldown
        }

    }
    fclose(log_file);
    munmap(map_base, st.st_size);
    close(fd);
    return 0;
}