#!/bin/bash

# Dynamic paths for the script and other directories
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
EXECUTABLE1="$PROJECT_DIR/bin/game_of_life"
EXECUTABLE2="$PROJECT_DIR/bin/game_of_life3"
DATA_DIR="$PROJECT_DIR/data"

# Dimensions and processes for testing
DIMENSIONS_LIST=(64 1024 4096)
PROCESSES_LIST=(1 2 4 8 16 30)

# Create the data directory if it doesn't exist
mkdir -p "$DATA_DIR"

# Execute tests for each dimension
for dimension in "${DIMENSIONS_LIST[@]}"; do
    # Create a CSV file for the current dimension
    DATA_FILE="$DATA_DIR/collected_data_for_${dimension}_size.csv"
    rm -f "$DATA_FILE"
    echo "dimension,processors,time_program_1,time_program_3" > "$DATA_FILE"

    # Run tests for the current matrix dimension
    for processes in "${PROCESSES_LIST[@]}"; do
        TOTAL_TIME_1=0
        TOTAL_TIME_2=0
        GENERATIONS=1000
        processors=$((processes * 4))

        # Repeat each execution 4 times for averaging
        for _ in {1..1}; do
            # Run the first program
            OUTPUT1=$(mpiexec -f "$PROJECT_DIR/machines1" -n "$processors" "$EXECUTABLE1" "$GENERATIONS" "$dimension")
            TIME1=$(echo "$OUTPUT1" | grep "Execution Time:" | awk '{print $3}')
            TOTAL_TIME_1=$(echo "$TOTAL_TIME_1 + $TIME1" | bc)

            # Run the second program
            OUTPUT2=$(mpiexec -f "$PROJECT_DIR/machines2" -n "$processes" "$EXECUTABLE2" "$GENERATIONS" "$dimension")
            TIME2=$(echo "$OUTPUT2" | grep "Execution Time:" | awk '{print $3}')
            TOTAL_TIME_2=$(echo "$TOTAL_TIME_2 + $TIME2" | bc)
        done

        # Calculate average times
        AVERAGE_TIME_1=$(echo "scale=2; $TOTAL_TIME_1 / 1" | bc)
        AVERAGE_TIME_2=$(echo "scale=2; $TOTAL_TIME_2 / 1" | bc)

        # Append results to the CSV file
        echo "$dimension,$processors,$AVERAGE_TIME_1,$AVERAGE_TIME_2" >> "$DATA_FILE"
        echo "Test completed for ${processors} processors, dimension ${dimension}"
    done

    echo "Tests completed for dimension ${dimension}"
done

echo "Data has been collected and stored in the ./data/ directory"
