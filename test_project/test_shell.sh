#!/bin/bash
# Shell Test Script

# Comment line 1
echo "Hello from shell script"

# Comment line 2
for i in {1..5}; do
    echo "Number: $i"  # Inline comment
    # Comment inside loop
    if [ $i -eq 3 ]; then
        echo "Middle number"
    fi
done

# Another comment
echo "Script finished"
