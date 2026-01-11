#!/bin/bash
set -euo pipefail

countFile="$1"
total="$2"
msg="$3"

lock="$countFile.lock"

{
    flock 9

    if [[ ! -f "$countFile" ]]; then
        echo 0 > "$countFile"
    fi

    read -r n < "$countFile"
    n=$((n + 1))
    echo "$n" > "$countFile"
    
    printf "[%d/%d] %s\n" "$n" "$total" "$msg"
} 9>"$countFile.lock"