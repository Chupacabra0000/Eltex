
#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

cd "$SCRIPT_DIR" || exit 1

CONFIG="$SCRIPT_DIR/observer.conf"
LOG="$SCRIPT_DIR/observer.log"

# Check configuration file
if [[ ! -f "$CONFIG" ]]; then
    echo "Configuration file not found: $CONFIG"
    exit 1
fi

# Check whether a script is running using /proc
is_running() {

    local target="$1"
    local proc
    local cmdline

    for proc in /proc/[0-9]*; do

        [[ -r "$proc/cmdline" ]] || continue

        cmdline=$(tr '\0' ' ' < "$proc/cmdline" 2>/dev/null) || continue

        if [[ "$cmdline" == *"$target"* ]]; then
            return 0
        fi

    done

    return 1
}

# Read the configuration file
while IFS= read -r script || [[ -n "$script" ]]; do

    # Ignore empty lines and comments
    [[ -z "$script" || "$script" == \#* ]] && continue

    # Check whether the file exists
    if [[ ! -f "$script" ]]; then
        echo "$(date '+%Y-%m-%d %H:%M:%S') ERROR: $script not found" >> "$LOG"
        continue
    fi

    # Check whether the script is executable
    if [[ ! -x "$script" ]]; then
        echo "$(date '+%Y-%m-%d %H:%M:%S') ERROR: $script is not executable" >> "$LOG"
        continue
    fi

    # Check whether the process is already running
    if ! is_running "$script"; then

        # Start the missing process in the background
        nohup "$script" >/dev/null 2>&1 &

        echo "$(date '+%Y-%m-%d %H:%M:%S') Restarted: $script" >> "$LOG"

    fi

done < "$CONFIG"
