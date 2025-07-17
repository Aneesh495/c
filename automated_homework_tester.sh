#!/bin/bash

# ============================================================================
# Automated Homework Validation and Stress Testing Framework
# ----------------------------------------------------------------------------
# This script orchestrates high-throughput, automated testing of C programming
# assignments. It executes test harnesses, manages test data directories, and
# provides diagnostic output for failed runs. Designed for rigorous validation
# and performance benchmarking, it is essential for ensuring correctness and
# robustness in systems-level coursework.
#
# Key Features:
#   - Batch execution of test binaries with configurable run counts
#   - Automated backup and restoration of test data directories
#   - Real-time diagnostic output and failure reporting
#   - Supports stress testing and regression analysis
# ============================================================================

HW=${HW:-hw1}
RUNS=${RUNS:-1000}
EXPECTED_SCORE=${EXPECTED_SCORE:-100}

function cleanup() {
    if ! [ "$HW" = "hw1" ]
    then
        rm -rf test_data_files
    fi
    if [ -d test_data_files_backup ]
    then
        mv -T test_data_files_backup test_data_files
    fi
    rm -rf "$tmpfile"
    exit 0
}

if ! [ -x "${HW}_test" ]
then
    echo "Cannot find ${HW}_test executable." >&2
    exit 1
fi

if [ -d test_data_files ] && ! mv -T test_data_files test_data_files_backup
then
    echo "Error: Cannot back up test_data_files." >&2
    exit 1
fi
trap cleanup EXIT

tmpfile=$(mktemp)

for i in $(seq 1 $RUNS)
do
    printf "\rRunning %d/%d..." "$i" "$RUNS" >&2
    if ! [ "$HW" = "hw1" ]
    then
        mkdir -p test_data_files
    fi
    "./${HW}_test" >"$tmpfile" 2>&1
    score="$?"
    if [ "$score" -lt "$EXPECTED_SCORE" ]
    then
        echo >&2
        echo >&2
        cat "$tmpfile"
        printf "\n\nFailed at run %d/%d. See output above.\n" "$i" "$RUNS" >&2
        if ! [ "$HW" = "hw1" ]
        then
            test -d "test_data_files_run_$i" && rm -rf "test_data_files_run_$i"
            mv test_data_files "test_data_files_run_$i"
            printf "Data directory saved as test_data_files_run_%d.\n" "$i" >&2
        fi
        break
    elif ! [ "$HW" = "hw1" ]
    then
        rm -rf test_data_files
    fi
done

if [ "$i" = "$RUNS" ]
then
    echo >&2
    echo "All tests successful." >&2
fi

exit 0
