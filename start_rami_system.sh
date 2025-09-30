#!/bin/bash

USER_HOME="/home/jrrosenbum"
RAMI_ROOT="$USER_HOME/RAMI"
LOG_DIR="$RAMI_ROOT/logs"

# Load kernel module
if ! lsmod | grep -q rami_module; then
    echo "🐧 Loading kernel module..."
    sudo insmod "$RAMI_ROOT/kernel/rami_module.ko"
fi

# Launch RAMI components
"$RAMI_ROOT/launch_rami.sh"
