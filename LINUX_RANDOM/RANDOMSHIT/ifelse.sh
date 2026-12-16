#!/bin/bash

if [ $# -ge 1 ]; then
    message=$1
else 
    message="quick commit"
fi

echo "$message"
