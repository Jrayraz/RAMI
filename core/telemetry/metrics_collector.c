#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    unsigned long total_allocations;
    unsigned long dedup_hits;
    unsigned long compression_savings_kb;
    unsigned long rami_pool_usage_kb;
    unsigned long ssd_write_cycles;
} RAMIMetrics;

static RAMIMetrics metrics = {0};

void rami_metrics_increment_allocations() {
    metrics.total_allocations++;
}

void rami_metrics_record_dedup_hit() {
    metrics.dedup_hits++;
}

void rami_metrics_add_compression_savings(unsigned long kb) {
    metrics.compression_savings_kb += kb;
}

void rami_metrics_update_pool_usage(unsigned long kb) {
    metrics.rami_pool_usage_kb = kb;
}

void rami_metrics_log_ssd_write(unsigned long cycles) {
    metrics.ssd_write_cycles += cycles;
}

RAMIMetrics rami_metrics_snapshot() {
    return metrics;
}
