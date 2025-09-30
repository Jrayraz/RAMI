#!/bin/bash

# This script starts the RAMI system.

RAMI_ROOT=$(dirname "$(readlink -f "$0")")
LOG_DIR="$RAMI_ROOT/logs"

echo "Starting RAMI system..."

# Start rami_daemon
echo "Starting rami_daemon..."
if [ -f "$RAMI_ROOT/daemon/rami_daemon" ]; then
    "$RAMI_ROOT/daemon/rami_daemon" > "$LOG_DIR/rami_daemon.log" 2>&1 &
    echo "rami_daemon started."
else
    echo "Error: rami_daemon not found!"
fi

# Compile and start prometheus_exporter
echo "Starting prometheus_exporter..."
if [ -f "$RAMI_ROOT/core/telemetry/prometheus_exporter.c" ]; then
    gcc "$RAMI_ROOT/core/telemetry/prometheus_exporter.c" "$RAMI_ROOT/user/ramictl/config_parser.o" -lmicrohttpd -o "$RAMI_ROOT/core/telemetry/rami_exporter"
    if [ -f "$RAMI_ROOT/core/telemetry/rami_exporter" ]; then
        "$RAMI_ROOT/core/telemetry/rami_exporter" > "$LOG_DIR/exporter.log" 2>&1 &
        echo "prometheus_exporter started."
    else
        echo "Error: rami_exporter compilation failed!"
    fi
else
    echo "Error: prometheus_exporter.c not found!"
fi

# Start dashboard API server
echo "Starting dashboard API server..."
if [ -f "$RAMI_ROOT/user/dashboard/api/server.py" ]; then
    cd "$RAMI_ROOT/user/dashboard/api" || exit
    if [ -d "venv" ]; then
        source "venv/bin/activate"
        python3 server.py > "$LOG_DIR/dashboard_api.log" 2>&1 &
        echo "Dashboard API server started."
    else
        echo "Error: Python virtual environment not found!"
    fi
else
    echo "Error: server.py not found!"
fi

echo "RAMI system startup complete."
