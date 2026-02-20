#!/bin/bash
INPUT=$(cat)
FILE_PATH=$(echo "$INPUT" | jq -r '.tool_input.file_path // empty')

# 只對 C++ 原始碼執行 clang-format
if [[ "$FILE_PATH" == *.cpp || "$FILE_PATH" == *.h || "$FILE_PATH" == *.hpp ]]; then
    clang-format -i "$FILE_PATH" 2>&1
fi

exit 0
