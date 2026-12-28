#!/bin/bash

echo "Enter filename:"
read filename

if [ -f "$filename" ]; then
    cat "$filename"
else
    echo "File not found"
fi