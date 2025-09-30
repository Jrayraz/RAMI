#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <microhttpd.h>
#include "metrics_collector.c"
#include "../../user/ramictl/config_parser.h"

static enum MHD_Result handle_request(void *cls,
                                      struct MHD_Connection *connection,
                                      const char *url,
                                      const char *method,
                                      const char *version,
                                      const char *upload_data,
                                      size_t *upload_data_size,
                                      void **con_cls) {
    RAMIMetrics m = rami_metrics_snapshot();
    char response[1024];

    snprintf(response, sizeof(response),
        "# HELP rami_total_allocations Total memory allocations\n"
        "rami_total_allocations %lu\n"
        "# HELP rami_dedup_hits Deduplication hits\n"
        "rami_dedup_hits %lu\n"
        "# HELP rami_compression_savings_kb Compression savings in KB\n"
        "rami_compression_savings_kb %lu\n"
        "# HELP rami_pool_usage_kb RAMI pool usage in KB\n"
        "rami_pool_usage_kb %lu\n"
        "# HELP rami_ssd_write_cycles SSD write cycles\n"
        "rami_ssd_write_cycles %lu\n",
        m.total_allocations, m.dedup_hits,
        m.compression_savings_kb, m.rami_pool_usage_kb,
        m.ssd_write_cycles
    );

    struct MHD_Response *resp = MHD_create_response_from_buffer(strlen(response),
        (void*)response, MHD_RESPMEM_PERSISTENT);
    MHD_queue_response(connection, MHD_HTTP_OK, resp);
    return MHD_YES;
}


void start_prometheus_exporter() {
    rami_config_load("/home/jrrosenbum/RAMI/config");
    RAMIConfig* config = rami_config_get();

    struct MHD_Daemon *daemon;
    daemon = MHD_start_daemon(MHD_USE_INTERNAL_POLLING_THREAD, config->telemetry_port,
                              NULL, NULL, &handle_request, NULL,
                              MHD_OPTION_END);
    if (daemon == NULL) {
        fprintf(stderr, "RAMI: Failed to start Prometheus exporter.\n");
        exit(1);
    }
    printf("RAMI: Prometheus exporter running on port %d\n", config->telemetry_port);
}
int main() {
    start_prometheus_exporter();
    while (1) pause(); // Keeps the daemon alive
    return 0;
}
