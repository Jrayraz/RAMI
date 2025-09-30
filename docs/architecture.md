# RAMI Architecture Overview

The Robust Adaptive Memory Infrastructure (RAMI) is designed as a modular and layered system to provide advanced memory management capabilities. Its architecture comprises a kernel module for low-level memory interception, a user-space daemon for policy enforcement, a command-line interface (CLI) for control, and a web-based dashboard for monitoring.

## High-Level Architecture

```mermaid
graph TD
    A[Applications] --> B(RAMI Kernel Module)
    B --> C(RAMI Daemon)
    C --> D{Core Services}
    D --> E[Memory Pool]
    C --> F(RAMI CLI)
    C --> G(Prometheus Exporter)
    G --> H[Prometheus/Grafana]
    C --> I(Dashboard API)
    I --> J[Web UI]
    subgraph User Space
        C
        F
        G
        I
        J
        H
    end
    subgraph Kernel Space
        B
    end
    subgraph Core RAMI Functionality
        D
        E
    end
```

## Component Breakdown

### 1. RAMI Kernel Module (`kernel/rami_module.ko`)

*   **Role:** The lowest-level component, operating within the Linux kernel. It intercepts memory allocation/deallocation requests and page fault events from applications. **Requires root privileges to load and operate.**
*   **Functionality:**
    *   Hooks into kernel memory management functions.
    *   Redirects memory operations to the RAMI Daemon for processing (e.g., deduplication, compression).
    *   Manages the interaction between user-space RAMI components and the physical memory.
    *   Provides mechanisms for page redirection and memory mapping.

### 2. RAMI Daemon (`daemon/rami_daemon`)

*   **Role:** The central user-space service that implements the core memory management logic. **Requires root privileges to interact with the RAMI Kernel Module and `/dev/rami`.**
*   **Functionality:**
    *   **Memory Allocator (`core/allocator`):** Manages the RAMI-controlled memory pool, handling requests from the kernel module.
    *   **Deduplication Engine (`core/deduplication`):** Identifies and merges identical memory pages or data blocks. Includes components like:
        *   `chunker_cdc.c`: Content-Defined Chunking for identifying data blocks.
        *   `bloom_filter.c`: Efficiently checks for potential duplicates.
        *   `hash_index.c`: Stores hashes of unique blocks for quick lookup.
    *   **Compression Engine (`core/compression`):** Compresses memory pages using algorithms like LZ4 and ZSTD to reduce memory footprint.
        *   `adaptive_selector.c`: Dynamically chooses the best compression algorithm.
        *   `compressor_lz4.c`, `compressor_zstd.c`: Implementations of compression algorithms.
    *   **Security (`core/security`):** (If enabled) Provides encryption, fingerprint guarding, and hash salting for data integrity and confidentiality.
    *   **Configuration Management:** Reads and applies settings from `config/rami.conf`.

### 3. RAMI CLI (`user/ramictl/ramictl`)

*   **Role:** A command-line utility for administrators and users to interact with the RAMI Daemon.
*   **Functionality:**
    *   Query system status and statistics.
    *   Configure RAMI parameters (e.g., enable/disable deduplication, compression).
    *   Perform administrative tasks.
    *   Communicates with the RAMI Daemon via inter-process communication (IPC).

### 4. Prometheus Exporter (`core/telemetry/rami_exporter`)

*   **Role:** Collects real-time metrics from the RAMI Daemon and exposes them in a Prometheus-compatible format.
*   **Functionality:**
    *   Gathers data on memory usage, deduplication ratios, compression effectiveness, and other performance indicators.
    *   Provides an HTTP endpoint for Prometheus to scrape metrics.

### 5. Dashboard API (`user/dashboard/api/server.py`)

*   **Role:** A Flask-based web API that serves data to the Web UI.
*   **Functionality:**
    *   Retrieves metrics and status information from the RAMI Daemon (potentially via the Prometheus Exporter or direct IPC).
    *   Provides endpoints for the Web UI to display system health, performance graphs, and configuration.

### 6. Web UI (`user/dashboard/web_ui`)

*   **Role:** A graphical user interface for monitoring and managing the RAMI system.
*   **Functionality:**
    *   Visualizes memory usage, deduplication savings, compression rates.
    *   Displays system alerts and events.
    *   Offers controls for basic configuration changes (via the Dashboard API).

## Data Flow and Interactions

1.  **Application Memory Access:** Applications make memory requests (e.g., `malloc`, `free`) which are intercepted by the **RAMI Kernel Module**.
2.  **Kernel-Daemon Communication:** The **RAMI Kernel Module** forwards relevant memory events and data to the **RAMI Daemon**.
3.  **Core Processing:** The **RAMI Daemon** applies deduplication, compression, and allocation policies using its **Core Services** (Allocator, Deduplication Engine, Compression Engine, Security).
4.  **Memory Pool Management:** The **RAMI Daemon** manages the actual physical memory within the **Memory Pool**.
5.  **Monitoring and Control:**
    *   The **RAMI CLI** communicates with the **RAMI Daemon** for configuration and status queries.
    *   The **Prometheus Exporter** pulls metrics from the **RAMI Daemon** and exposes them for external monitoring tools (e.g., Prometheus, Grafana).
    *   The **Dashboard API** retrieves data (possibly from the Daemon or Exporter) and serves it to the **Web UI** for graphical representation and user interaction.

This layered architecture ensures efficient, low-latency memory management at the kernel level while providing flexible control and monitoring capabilities in user space. 