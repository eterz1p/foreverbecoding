#!/bin/bash
# quick new c file for test etc.

if [ $# -eq 1 ]; then
  filename="$1.c"
else
  filename="main.c"
fi

printf "#include <stdio.h>\nint main(void)\n{\n  return 0;\n}\n" > "$filename"

code "$filename"
echo "Happy coding!"