*This project has been created as part of the 42 curriculum by acaldeir*

# push\_swap

A sorting algorithm project that challenges you to sort a stack of integers using a limited set of operations, with the goal of using the minimum number of moves.

## Description

push\_swap is a 42 school project focused on algorithm optimization and data structure manipulation. The program receives a list of integers as arguments and outputs a sequence of instructions to sort them using two stacks (a and b) and a specific set of allowed operations.

### Goal

- Sort a stack of integers in ascending order using the minimum number of operations  
- Understand and implement efficient sorting algorithms adapted to stack-based operations  
- Optimize for both time complexity and instruction count

### Algorithm

The project implements the **Turk Sort** algorithm for stacks larger than 3 elements:

- Push all but 3 elements from stack A to stack B via a median-guided partition to pre-sort chunks  
- Sort the remaining 3 elements in stack A  
- Calculate the most efficient moves to push each element from B back to A in the optimal position  
- Use "cost calculation" to determine which element in B requires the fewest combined moves  
- Optimize moves by using simultaneous rotations (rotate both stacks when beneficial)

For 2 elements: simple swap if needed  
For 3 elements: specialized 3-element sorting routine

## Instructions

### Compilation

make

This creates the `push_swap` executable.

### Execution

Run:

./push\_swap \[list of integers\]

Examples:

\# Sort 5 random numbers

./push\_swap 4 67 3 87 23

\# With negative numbers

./push\_swap \-2 1 \-5 4 0

\# Single quoted argument

./push\_swap "3 2 1 0"

**Output:** A list of operations to sort the stack (one per line)

### Available Operations

- `sa` : swap first 2 elements of stack a  
- `sb` : swap first 2 elements of stack b  
- `ss` : sa and sb simultaneously  
- `pa` : push top element of b to a  
- `pb` : push top element of a to b  
- `ra` : rotate stack a (shift up all elements by 1\)  
- `rb` : rotate stack b  
- `rr` : ra and rb simultaneously  
- `rra` : reverse rotate stack a (shift down all elements by 1\)  
- `rrb` : reverse rotate stack b  
- `rrr` : rra and rrb simultaneously

### Error Handling

The program outputs `Error` (followed by a newline) to stderr and exits when:

- Arguments contain non-numeric characters  
- Arguments contain numbers outside the INT range (-2147483648 to 2147483647\)  
- There are duplicate numbers

### Performance Benchmarks

- 3 numbers: max 3 operations  
- 5 numbers: max 12 operations  
- 100 numbers: max 700 operations (5 points), max 900 (4 points), max 1100 (3 points)  
- 500 numbers: max 5500 operations (5 points), max 7000 (4 points), max 8500 (3 points)

### Testing

Build first:

make && make bonus

Quick checks:
```bash
# Small case
./push_swap 2 1 | ./checker 2 1

# Random 5 numbers
ARG=$(shuf -i 1-100 -n 5 | tr '\n' ' ')
./push_swap $ARG | ./checker $ARG

# Random 100 numbers - verify with both checkers (sequential)
ARG=$(shuf -i 1-500 -n 100 | tr '\n' ' ')
./push_swap $ARG > ops.txt
./checker $ARG < ops.txt && ./checker_linux $ARG < ops.txt
```

Memory leaks (if `valgrind` is available):

valgrind \--leak-check=full \--error-exitcode=1 ./push\_swap 5 3 1 2 4

## Technical Choices

### Data Structures

- **Linked List:** Stack implementation using singly-linked list for O(1) push/pop operations  
- **Index-based sorting:** Each element is assigned a rank (index) from 1 to n based on its value, simplifying comparisons

### Memory Management

- All allocations are properly freed before exit  
- Error paths carefully free partial allocations  
- Valgrind-verified zero memory leaks across all code paths

### Code Organization

- `parse.c`: Input validation and parsing  
- `parse_split.c`: String tokenization (handles multiple arguments or single quoted argument)  
- `parse_utils.c`: Helper functions (digit checking, duplicate detection, etc.)  
- `build_stack.c`: Stack construction and index calculation  
- `push_swap.c`: Main entry point  
- `base_moves.c`: Basic stack operations (swap, push, rotate)  
- `rotate_moves.c`: Additional rotation operations  
- `turk_sort.c`: Main sorting algorithm implementation  
- `turk_sort_calcs.c`: Cost calculation for optimal move selection  
- `turk_sort_do.c`: Move execution routines

## Features

- ✅ Handles any size input (up to INT\_MAX/INT\_MIN range)  
- ✅ Supports both space-separated arguments and single quoted argument  
- ✅ Handles leading zeros and \+/- signs  
- ✅ Optimized for minimum instruction count  
- ✅ Zero memory leaks (valgrind verified)  
- ✅ Comprehensive error handling

## Resources

### Classic References

- **Sorting Algorithms:**  
    
  - [Turk Sort Algorithm explanation](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a)  
  - [Push-swap Turk algorithm explained in 6 steps](https://pure-forest.medium.com/push-swap-turk-algorithm-explained-in-6-steps-4c6650a458c0)  
  - [Push-swap overview by Ayogun](https://medium.com/@ayogun/push-swap-c1f5d2d41e97)  
  - [Dan Sylvain’s push\_swap implementation](https://dansylvain.com/blog/algorithm/my-implementation-of-the-42-push-swap-project)  
  - [push\_swap visualization tool](https://github.com/o-reo/push_swap_visualizer)  
  - [push\_swap tester](https://github.com/LeoFu9487/push_swap_tester.git)


- **42 Subject:** push\_swap project PDF (available on intra.42.fr)

### AI Usage

**GitHub Copilot** was used as a coding assistant for the following tasks:

1. **Memory Leak Debugging:**  
     
   - Helped understand valgrind output and trace allocation/deallocation patterns  
   - Helped understand edge cases where partial string allocations weren't properly freed

   

2. **Documentation:**  
     
   - Helped in cleaning and making function comments more comprehensive  
   - Cleaned and structured this README for more clarity.

