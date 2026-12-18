
#!/bin/bash

# Get the name used to execute this script
SCRIPT_NAME="$(basename "$0")"

# The original script must not execute
if [[ "$SCRIPT_NAME" == "template_task.sh" ]]; then
    echo "я бригадир, сам не работаю"
    exit 0
fi

# Report file
REPORT="report_${SCRIPT_NAME}.log"

# Main FIFO created by cuckoo.sh
FIFO="/run/cuckoo/cuckoo.fifo"

# Private response FIFO for this process
PID=$$
REPLY_FIFO="/tmp/cuckoo_reply_$PID"

# Logging function
log_message() {
    echo "$(date '+%Y-%m-%d %H:%M:%S') [$PID] $1" >> "$REPORT"
}

# Check that the main FIFO exists
if [[ ! -p "$FIFO" ]]; then
    echo "Cuckoo FIFO is not available"
    exit 1
fi

# Create private response FIFO
rm -f "$REPLY_FIFO"
mkfifo "$REPLY_FIFO" || exit 1

# Remove response FIFO when script exits
trap 'rm -f "$REPLY_FIFO"' EXIT

# Record startup
START_TIME=$(date +%s)

log_message "Скрипт запущен"

# Read process name from procfs
PROCESS_NAME=$(cat "/proc/$PID/comm")

# Send request to cuckoo.sh
REQUEST="$PROCESS_NAME[$PID]: how much time do I have?"

printf '%s\n' "$REQUEST" > "$FIFO"

# Wait for response
read -r N < "$REPLY_FIFO"

# Validate response
if [[ ! "$N" =~ ^([2-9]|10)$ ]]; then
    echo "Invalid response from cuckoo.sh"
    exit 1
fi

# Wait for the assigned number of seconds
sleep "$N"

# Calculate actual working time
END_TIME=$(date +%s)
WORK_TIME=$(( END_TIME - START_TIME ))

# Record completion
log_message "Скрипт завершился, работал $WORK_TIME секунд."
