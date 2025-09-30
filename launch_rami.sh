
#!/bin/bash

USER_HOME="/home/jrrosenbum"
RAMI_ROOT="$USER_HOME/RAMI"
LOG_DIR="$RAMI_ROOT/logs"
TELEMETRY_DIR="$RAMI_ROOT/core/telemetry"
DASHBOARD_API_DIR="$RAMI_ROOT/user/dashboard/api"
RAMICTL_DIR="$RAMI_ROOT/user/ramictl"
LIB_DIR="$RAMI_ROOT/core/lib"
ALLOCATOR_DIR="$RAMI_ROOT/core/allocator"

echo "🚀 Launching RAMI System..."

mkdir -p "$LOG_DIR"

# 1. Compile libraries
echo "📦 Compiling libraries..."
cd "$LIB_DIR" || exit
make
cd "$ALLOCATOR_DIR" || exit
make
cd "$RAMICTL_DIR" || exit
make

# 2. Compile and launch Prometheus exporter
echo "📡 Compiling Prometheus exporter..."
cd "$TELEMETRY_DIR" || exit
gcc prometheus_exporter.c -lmicrohttpd -o rami_exporter "$RAMICTL_DIR/config_parser.o" 2>&1 | tee "$LOG_DIR/system_compile.log"

if [ $? -ne 0 ]; then
    echo "❌ Exporter compile failed. Check $LOG_DIR/system_compile.log"
    exit 1
fi

echo "📡 Launching Prometheus exporter..."
if pgrep -x "rami_exporter" > /dev/null; then
    echo "✅ Exporter already running."
else
    ./rami_exporter > "$LOG_DIR/exporter.log" 2>&1 &
    EXPORTER_PID=$!
    echo "✅ Exporter running (PID $EXPORTER_PID)"
fi

# 3. Launch Flask dashboard API
echo "🧠 Launching dashboard API..."
cd "$DASHBOARD_API_DIR" || exit
pipenv run python3 server.py > "$LOG_DIR/dashboard_api.log" 2>&1 &
DASHBOARD_PID=$!
echo "✅ Dashboard API running (PID $DASHBOARD_PID)"

# 4. Compile and launch RAMI Daemon
echo "😈 Compiling RAMI Daemon..."
cd "$RAMICTL_DIR" || exit
gcc rami_daemon.c "$LIB_DIR/dedup.o" "$ALLOCATOR_DIR/rami_alloc.o" -o rami_daemon config_parser.o -lcrypto 2>&1 | tee "$LOG_DIR/daemon_compile.log"
if [ $? -ne 0 ]; then
    echo "❌ Daemon compile failed. Check $LOG_DIR/daemon_compile.log"
    exit 1
fi

echo "😈 Launching RAMI Daemon..."
sudo ./rami_daemon > "$LOG_DIR/rami_daemon.log" 2>&1 &
DAEMON_PID=$!
echo "✅ RAMI Daemon running (PID $DAEMON_PID)"

# 5. Compile and launch RAMI CLI
echo "🛠️ Compiling RAMI CLI..."
cd "$RAMICTL_DIR" || exit
gcc main.c cli_interface.o "$LIB_DIR/dedup.o" "$ALLOCATOR_DIR/rami_alloc.o" -o ramictl config_parser.o -lcrypto 2>&1 | tee "$LOG_DIR/cli_compile.log"

if [ $? -ne 0 ]; then
    echo "❌ CLI compile failed. Check $LOG_DIR/cli_compile.log"
    exit 1
fi

echo "🧪 Running RAMI CLI status check..."
./ramictl status > "$LOG_DIR/cli_status.log" 2>&1

echo "✅ RAMI CLI initialized."

# Summary
echo "🎯 RAMI System Launched:"
echo "  - Prometheus Exporter: PID $EXPORTER_PID"
echo "  - Dashboard API:       PID $DASHBOARD_PID"
echo "  - RAMI Daemon:         PID $DAEMON_PID"

echo "  - CLI Status:          See $LOG_DIR/cli_status.log"

exit 0
