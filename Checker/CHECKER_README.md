*This project has been created as part of the 42 curriculum by acaldeir*

# Push Swap Checker Implementation Summary

## Overview

The **checker** bonus program validates that a sequence of operations correctly sorts a stack for your `push_swap` project.

## Components

- `checker.c`: main logic, instruction loop, and stack orchestration  
- `checker_helpers.c`: `is_sorted()` shared helper  
- `get_next_line.*`: stdin line reader  
- Core project sources: parsing, stack building, and move operations reused from `push_swap`

## How the Checker Works

### Input Validation

./checker \[list of integers\]

1. Validates arguments (no duplicates, valid integer range)  
2. Builds stack A from arguments (first arg at top)  
3. Returns error if invalid input

### Instruction Processing

Reads instructions from stdin, one per line:

- `sa`, `sb`, `ss` → Swap operations  
- `pa`, `pb` → Push operations  
- `ra`, `rb`, `rr` → Rotate operations  
- `rra`, `rrb`, `rrr` → Reverse rotate operations

### Output

- **OK**: Stack A sorted \+ Stack B empty  
- **KO**: Otherwise  
- **Error**: To stderr on any error

## Testing Examples

\# Test with sorted input (already OK)

echo "" | ./checker 1 2 3

\# Output: OK

\# Test with unsorted input and operations

./push\_swap 3 2 1 | ./checker 3 2 1

\# Output: (operations from push\_swap)

\#         OK (if operations are correct)

\# Test with invalid instructions

echo "invalid" | ./checker 1 2 3

\# Output: Error (to stderr)

\# Test with duplicate arguments

./checker 1 1

\# Output: Error (to stderr)

\# Test with out-of-range integers

./checker 2147483648

\# Output: Error (to stderr)

## Compilation

\# Build checker only

make bonus

\# Full rebuild

make fclean && make all && make bonus

\# Clean

make clean

## Key Features

✅ Norminette-compliant `checker.c` with small helpers  
✅ Reuses existing parsing, stack building, and operations  
✅ Error handling for input and instructions  
✅ Uses get\_next\_line for stdin  
✅ Supports all 11 operations: sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb, rrr

## Requirements Met

✅ Program name: `checker`  
✅ Takes stack as argument (first arg at top)  
✅ Stops and displays nothing with no arguments  
✅ Reads instructions from stdin  
✅ Executes all 11 stack operations  
✅ Displays "OK\\n" if stack A sorted and stack B empty  
✅ Displays "KO\\n" otherwise  
✅ Displays "Error\\n" on errors (to stderr)  
✅ Handles: non-integers, out-of-range, duplicates, invalid instructions  
✅ Uses get\_next\_line from previous project  
