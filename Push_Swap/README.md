*This activity has been created as part of the 42 curriculum by emechali, cbrouchi.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (**a** and **b**) and a limited set of operations. The program prints the list of operations that sorts stack **a** in ascending order, with the smallest number at the top. The goal is to use as few operations as possible.

Available operations:

| Operation | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the first two elements of a / b / both |
| `pa` / `pb` | move the top element of b to a / of a to b |
| `ra` / `rb` / `rr` | rotate a / b / both: the first element becomes the last |
| `rra` / `rrb` / `rrr` | reverse rotate a / b / both: the last element becomes the first |

The binary embeds four strategies, each in a different complexity class, measured in **number of push_swap operations generated**:

| Strategy | Flag | Complexity | Algorithm |
|---|---|---|---|
| Simple | `--simple` | O(n²) | selection sort (minimum extraction) |
| Medium | `--medium` | O(n√n) | chunk sort with √n-sized chunks |
| Complex | `--complex` | O(n log n) | binary LSD radix sort on indexes |
| Adaptive | `--adaptive` (default) | depends on disorder | selects one of the three above |

## Instructions

### Compilation

```bash
make        # builds libft then push_swap
make clean  # removes object files
make fclean # removes object files, libft.a and push_swap
make re     # fclean + all
```

### Usage

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

- The first integer is the top of stack a.
- Flags can be placed anywhere among the arguments.
- Without a strategy flag, `--adaptive` is used.
- At most one strategy flag is accepted. Giving two is an error.
- Without any argument, the program prints nothing.

Examples:

```bash
./push_swap 2 1 3 6 5 8
./push_swap --complex 4 67 3 87 23
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
./push_swap --bench $(shuf -i 0-9999 -n 500) 2> bench.txt | wc -l
```

### Errors

The program prints `Error` followed by a newline on the standard error, and exits with status 1, when:

- an argument is not an integer (`abc`, `1a`, `-`, `+`, empty string);
- an integer is outside the `int` range (for example `2147483648`);
- a value appears twice (`1 2 1`, `0 -0`, `+5 5`);
- an unknown flag is given (`--simplex`), or two strategy flags are given.

Integers must be passed as separate arguments. A single quoted string such as `"3 2 1"` is rejected, as the subject only uses separate arguments (`$ARG` unquoted).

### Benchmark mode

With `--bench`, the operations are still printed on stdout, and the following metrics are printed on **stderr** after sorting:

```
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 9
[bench] sa: 0 sb: 0 ss: 0 pa: 2 pb: 2
[bench] ra: 4 rb: 0 rr: 0 rra: 1 rrb: 0 rrr: 0
```

The strategy line shows the strategy requested and the complexity class of the algorithm actually run. In adaptive mode, this class depends on the measured disorder.

## Project structure

```
.
├── Makefile
├── push_swap.h
├── main.c                  argument reading, flag parsing, program flow
├── utils/
│   ├── parser.c            argument validation, ft_atol, selectors
│   ├── create_stack.c      stack creation, indexing, is_sorted
│   ├── push_swap_utils.c   stack helpers (new, last, add_back, clear, size)
│   └── bench.c             benchmark output
├── operations/             the 11 operations, each one counted for the bench
├── algos/
│   ├── simple.c            O(n²) selection sort, sort_3
│   ├── medium.c            O(n√n) chunk sort
│   ├── complex.c           O(n log n) radix sort
│   └── adaptive.c          disorder computation, strategy dispatch
└── libft/
```

## Algorithms

### Common preparation: indexing

Each value is replaced by its rank, called its **index**: the smallest value gets index 0, the largest gets index n-1. All algorithms work on indexes. This turns any set of integers (negative, large, sparse) into the range `0..n-1`, which makes chunk boundaries and radix bits simple to compute. Indexing is done in C before any operation, so it does not count in the operation complexity.

All strategies first check whether the stack is already sorted: if so, no operation is printed. Stacks of 3 elements are sorted by `sort_3` in at most 2 operations, and stacks of 2 elements with at most one `sa`.

### Simple: selection sort, O(n²)

**Method.** While stack a has more than 3 elements, find the smallest remaining index, bring it to the top of a by the shortest direction (`ra` if it is in the upper half, `rra` otherwise), and push it to b. Sort the last 3 elements with `sort_3`, then push everything back to a with `pa`. Since b receives the elements in increasing order, they come back in the right order.

**Complexity.** Bringing one element to the top costs at most n/2 rotations, plus one `pb` and one `pa`. For n elements: at most n²/2 + 2n operations, so **O(n²)**.

**Why this method.** It is the simplest correct strategy, it is optimal for very small stacks (up to 5 elements, it uses at most 10 operations), and the medium and complex strategies delegate stacks of 5 elements or fewer to it.

### Medium: chunk sort, O(n√n)

**Method.**

1. The indexes are split into consecutive chunks of size `2 × (n / ⌊√n⌋)`, which is about 2√n (for 100 numbers: chunks of 20; for 500: chunks of 44).
2. **Phase 1.** For each chunk, in increasing order: find, in a, the element of the current chunk that is the cheapest to bring to the top (the first one from the top or the last one from the bottom), bring it up with `ra` or `rra`, and push it to b. If it belongs to the lower half of its chunk, it is sent to the bottom of b with `rb`. Inside a chunk, the order does not matter.
3. **Phase 2.** While b is not empty, bring the largest index of b to its top by the shortest direction (`rb` or `rrb`) and push it to a. During this phase, b always contains indexes `0..k-1`, so its maximum is simply `k-1`.

The `rb` trick splits each chunk into two halves inside b: the upper halves stay near the top and the lower halves near the bottom. B ends up roughly ordered, so in phase 2 the maximum is always close to the top or to the bottom.

**Complexity.** Let c = 2√n be the chunk size, so there are about √n / 2 chunks.
- Phase 1: for one chunk, the elements of a that do not belong to it are rotated out of the way at most once, so pushing a whole chunk costs O(n) operations. Over √n / 2 chunks: O(n√n).
- Phase 2: thanks to the chunk order, the maximum of b is always within one chunk (O(c) = O(√n) positions) of the top or the bottom of b. For n elements: O(n√n).

Total: **O(n√n)**. Using chunks of 2√n instead of √n only changes the constant factor, not the class. The factor 2 was chosen by measuring several values.

### Complex: radix sort, O(n log n)

**Method.** Indexes are written in binary. There is one pass per bit, from the least significant to the most significant. During a pass, each element of a is read once: if its current bit is 0, it is pushed to b (`pb`), otherwise it is rotated to the bottom of a (`ra`). The order of arrival is preserved in both groups, which is what makes radix sort correct: each pass sorts on one bit without undoing the previous ones.

**Optimization.** Instead of pushing all of b back to a after each pass, the elements of b are already sorted on the **next** bit: those whose next bit is 1 go back to a (`pa`), the others stay in b (`rb`). This avoids a useless `pa` followed by a `pb` for every element that would go straight back to b. After the last pass, b is emptied with `pa`.

**Complexity.** There are ⌈log₂ n⌉ passes. Each pass reads each element of a and b at most once: at most 2n operations per pass, plus at most n final `pa`. Total: at most 2n × ⌈log₂ n⌉ + n operations, so **O(n log n)**.

The number of operations depends only on n, not on the order of the input: for a given n, the set of indexes is always `0..n-1`, so each pass moves the same number of elements. It is always **913** operations for 100 numbers and **5 765** for 500. Without the optimization above, it would be 1 084 and 6 784.

### Adaptive

**Disorder.** Before any operation, the program computes the disorder as defined by the subject: the proportion of pairs (i, j), with i before j, such that a[i] > a[j]. It is 0 for a sorted stack and 1 for a stack in reverse order. This computation is done in C and costs no operation.

**Selection.**

| Disorder | Method | Complexity |
|---|---|---|
| disorder < 0.2 | selection sort | O(n²) |
| 0.2 ≤ disorder < 0.5 | chunk sort | O(n√n) |
| disorder ≥ 0.5 | radix sort | O(n log n) |

**Thresholds.** The thresholds 0.2 and 0.5 are the ones imposed by the subject, together with the complexity class required in each regime. Our choice is the method used inside each regime: each one is the algorithm of the required class described above, so the class of the adaptive strategy in each regime is exactly the class of the method it calls. Random inputs have a disorder close to 0.5, so both the medium and the complex methods are used on random inputs, and both meet the performance targets.

**Space.** All strategies use the two stacks (n nodes in total) and a constant number of extra variables: O(n) memory.

## Results

Worst result over 20 to 30 random inputs per size, checked for correctness:

| Mode | 100 numbers | 500 numbers |
|---|---|---|
| `--simple` | 1 602 | 34 135 |
| `--medium` | 702 | 6 196 |
| `--complex` | 913 | 5 765 |
| default (adaptive) | 913 | 6 258 |

The default mode stays under 1 500 operations for 100 numbers and under 8 000 for 500 numbers.

## Resources

- Subject of the project (42).
- [Sorting algorithm](https://en.wikipedia.org/wiki/Sorting_algorithm), Wikipedia: overview and complexity of classic sorts.
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort), Wikipedia.
- [Bucket sort](https://en.wikipedia.org/wiki/Bucket_sort), Wikipedia: the idea behind chunk-based sorting.
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort), Wikipedia: LSD radix sort and its stability requirement.
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)), Wikipedia: the pair counting used for the disorder metric.
- Valgrind documentation, used to check memory leaks.

### Use of AI

We used Claude (Anthropic) as a tutor and reviewer during the project:

- **Explanations:** pointers and double pointers, linked list operations, the principles of chunk sort and radix sort (with examples worked on paper), binary representation and bit extraction, the complexity model of the subject.
- **Code review and debugging:** finding bugs in our operations, parsing and algorithms, mostly by asking questions and pointing at the faulty lines rather than giving the fix.
- **Testing:** compiling, running and measuring the program on many random inputs, checking memory with valgrind, and checking the output against the subject.
