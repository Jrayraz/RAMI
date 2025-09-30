
#!/bin/bash

USER_HOME=$(getent passwd $SUDO_USER | cut -d: -f6)

echo "🔧 RAMI Setup Script Starting..."

# Update system
sudo apt update && sudo apt upgrade -y

# Install core dependencies
echo "📦 Installing dependencies..."
sudo apt install -y build-essential libssl-dev lz4 liblz4-dev zstd libzstd-dev python3 python3-pip python3-venv libmicrohttpd-dev bpfcc-tools linux-headers-$(uname -r) plocate libpolly-18-dev pipenv
sudo updatedb

if [ ! -f "/usr/lib/llvm-18/lib/libPolly.a" ]; then
    echo "❌ libPolly.a not found. Please check the installation of libpolly-18-dev."
    exit 1
fi

# Create a symbolic link for libPolly.a
sudo ln -s -f /usr/lib/llvm-18/lib/libPolly.a /usr/lib/libPolly.a

if [ ! -d "$USER_HOME/bcc" ]; then
    git clone https://github.com/iovisor/bcc.git "$USER_HOME/bcc"
fi
cd "$USER_HOME/bcc"
if [ ! -d "build" ]; then
    mkdir build
fi
cd build
cmake ..
make
sudo make install

# Set up Python environment for dashboard API
echo "🐍 Setting up Python environment..."
cd "$USER_HOME/RAMI/user/dashboard/api" || exit
pipenv install flask

# Unload kernel module if it's already loaded
if lsmod | grep -q rami_module; then
    echo "🐧 Unloading existing kernel module..."
    sudo rmmod rami_module
fi

# Compile kernel module
echo "🐧 Compiling kernel module..."
cd "$USER_HOME/RAMI/kernel" || exit
make

# Load kernel module
echo "🐧 Loading kernel module..."
sudo insmod rami_module.ko

# Compile libraries
echo "📦 Compiling libraries..."
cd "$USER_HOME/RAMI/core/lib" || exit
make
cd "$USER_HOME/RAMI/core/allocator" || exit
make
cd "$USER_HOME/RAMI/user/ramictl" || exit
make

# Compile user-space applications
echo "🛠️ Compiling user-space applications..."
cd "$USER_HOME/RAMI/user/ramictl" || exit
gcc main.c config_parser.o cli_interface.o "$USER_HOME/RAMI/core/lib/dedup.o" "$USER_HOME/RAMI/core/allocator/rami_alloc.o" -o ramictl -lcrypto
gcc rami_daemon.c "$USER_HOME/RAMI/core/lib/dedup.o" "$USER_HOME/RAMI/core/allocator/rami_alloc.o" config_parser.o -o rami_daemon -lcrypto

# Set executable permissions for CLI and setup scripts
echo "🔐 Setting permissions..."
chmod +x "$USER_HOME/RAMI/user/ramictl/ramictl"
chmod +x "$USER_HOME/RAMI/user/ramictl/rami_daemon"
chmod +x "$USER_HOME/RAMI/setup_rami.sh"

# Optional: create RAMI pool mount point
echo "📁 Creating RAMI pool directory..."
sudo mkdir -p /mnt/rami_pool
sudo chown "$SUDO_USER":"$SUDO_USER" /mnt/rami_pool

# Create RAMI deduplication index storage directory
echo "📁 Creating RAMI deduplication index storage directory..."
sudo mkdir -p /mnt/rami_pool
sudo chown "$SUDO_USER":"$SUDO_USER" /rami/index_store

# Confirm setup
echo "✅ RAMI environment initialized."
echo "Next steps:"
echo "  - Run RAMI CLI: $USER_HOME/RAMI/user/ramictl/ramictl"

exit 0
