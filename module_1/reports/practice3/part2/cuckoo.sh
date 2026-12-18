
#!/bin/bash

# Find the FIFO path from the command-line argument
FIFO=""

for arg in "$@"; do
    case "$arg" in
        --pishitesuda=*)
            FIFO="${arg#*=}"
            ;;
    esac
done

# Check that the FIFO path is absolute
if [[ -z "$FIFO" || "$FIFO" != /* ]]; then
    echo "Usage: $0 --pishitesuda=/absolute/path"
    exit 1
fi

# Get the directory containing this script
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

LOG="$SCRIPT_DIR/cuckoo.log"

# Create the parent directory if necessary
mkdir -p "$(dirname "$FIFO")"

# Create the named pipe
if [[ -e "$FIFO" && ! -p "$FIFO" ]]; then
    echo "Error: $FIFO exists but is not a FIFO"
    exit 1
fi

if [[ ! -p "$FIFO" ]]; then
    mkfifo "$FIFO" || exit 1
fi

# Function for logging messages
log_message() {
    echo "$(date '+%Y-%m-%d %H:%M:%S') $1" >> "$LOG"
}

# Cleanup function
shutdown() {
    trap - SIGTERM SIGINT

    log_message "Shutdown!"

    # Close FIFO descriptor
    exec 3>&-

    # Remove named pipe
    rm -f "$FIFO"

    exit 0
}

# Handle termination signals
trap shutdown SIGTERM SIGINT

# Startup message
log_message "Startup!"

echo "Cuckoo service started."
echo "FIFO: $FIFO"

# Open FIFO for reading and writing.
# Opening it in read/write mode prevents EOF when clients disconnect.
exec 3<>"$FIFO" || exit 1

# Continuously receive requests
while true; do

    if IFS= read -r -u 3 request; then

        # Expected format:
        # NAME[PID]: how much time do I have?

        if [[ "$request" =~ ^(.+)\[([0-9]+)\]:\ how\ much\ time\ do\ I\ have\?$ ]]; then

            NAME="${BASH_REMATCH[1]}"
            PID="${BASH_REMATCH[2]}"

            # Generate a number between 2 and 10
            N=$(( RANDOM % 9 + 2 ))

            # Record the request and answer
            log_message "$NAME[$PID] $N"

            # Send response to the client's private FIFO
            REPLY_FIFO="/tmp/cuckoo_reply_$PID"

            if [[ -p "$REPLY_FIFO" ]]; then
                printf '%s\n' "$N" > "$REPLY_FIFO"
            fi

        fi
    fi

done
