#!/bin/bash
USER_HOME=$(getent passwd $SUDO_USER | cut -d: -f6)
LOG_DIR="$USER_HOME/logs/"
LOGFILE="$LOG_DIR/check_mem.log"
mkdir -p "$LOG_DIR"
touch "$LOGFILE"
exec > >(tee -a "$LOGFILE") 2>&1
echo "Logging started at ($date)"

free -h

vmstat 1 5

cat /proc/meminfo

cat /proc/zoneinfo

perf stat -e page-faults,minor-faults,major-faults sleep 5

/usr/share/bcc/tools/memleak

/usr/share/bcc/tools/pagefaults
