*This project has been created as part of the 42 curriculum by marcde-c, dieandra.*

# push_swap

## Description

`push_swap` is a 42 project whose goal is to sort a list of integers using two
stacks and a restricted set of operations.

At the beginning, stack `a` contains the input values and stack `b` is empty.
The program does not print the sorted numbers. Instead, it calculates and prints
a sequence of Push_swap instructions that leaves stack `a` sorted in ascending
order and stack `b` empty.

The allowed operations are:

* `sa`, `sb`, `ss` — swap the first two elements of one or both stacks;
* `pa`, `pb` — move the top element from one stack to the other;
* `ra`, `rb`, `rr` — rotate one or both stacks;
* `rra`, `rrb`, `rrr` — reverse rotate one or both stacks.

This version implements four sorting strategies:

* `--simple` — an `O(n²)` insertion-sort adaptation;
* `--medium` — an `O(n * sqrt(n))` chunk-based strategy;
* `--complex` — an `O(n log n)` binary radix strategy;
* `--adaptive` — selects an internal method according to the measured disorder
  of the input.

The adaptive strategy is used by default when no selector is provided.

The bonus part adds a `checker` program that replays a sequence of operations on
the input stack and reports whether it really sorts it.

In this project, algorithmic complexity is measured by the number of Push_swap
operations generated, not only by the internal execution time of the C code.

## Instructions

Compile the project with:

```sh
make
```

Other available Makefile rules are:

```sh
make clean
make fclean
make re
make bonus
```

`make bonus` builds the `checker` program of the bonus part.

Run the program by passing a list of integers:

```sh
./push_swap 4 67 3 87 23
```

The values may also be passed inside a single quoted argument:

```sh
./push_swap "4 67 3 87 23"
```

A sorting strategy can be selected explicitly:

```sh
./push_swap --simple 5 4 3 2 1
./push_swap --medium 5 4 3 2 1
./push_swap --complex 5 4 3 2 1
./push_swap --adaptive 5 4 3 2 1
```

`--adaptive` is the default behavior:

```sh
./push_swap 5 4 3 2 1
```

The selector flag may be provided together with the input values. Invalid or
unknown flags are treated as errors.

## Verifying the result

The output can be sent to the checker provided for the project:

```sh
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker_linux $ARG
```

A valid sequence produces:

```text
OK
```

The number of generated operations can be counted with:

```sh
ARG=$(shuf -i 0-9999 -n 100)
./push_swap $ARG | wc -l
```

For a 500-number test:

```sh
ARG=$(shuf -i 0-9999 -n 500)
./push_swap $ARG | wc -l
```

## Benchmark mode

The optional `--bench` flag prints information about the selected strategy and
the generated operations.

```sh
ARG="4 67 3 87 23"
./push_swap --bench $ARG
```

Benchmark information is written to the standard error, while the operation
sequence remains on the standard output. This allows both streams to be handled
separately:

```sh
ARG="4 67 3 87 23"
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
cat bench.txt
```

The benchmark includes:

* the initial disorder percentage;
* the strategy selected;
* its theoretical complexity class;
* the total number of operations;
* the count of each individual operation.

## Input and error handling

The program accepts signed integer values within the `int` range.

It detects errors such as:

* non-numeric arguments;
* duplicated values;
* values below `INT_MIN` or above `INT_MAX`;
* empty arguments;
* malformed numbers;
* invalid strategy flags.

In case of an error, the program writes:

```text
Error
```

to the standard error.

Examples:

```sh
./push_swap 1 2 two 3
./push_swap 1 2 2 3
./push_swap 2147483648
./push_swap ""
./push_swap --unknown 3 2 1
```

When no values are provided, the program displays nothing.

## Project structure

```text
.
├── Makefile
├── README.md
├── PROJECT_REVIEW.md
├── checker_bonus.c
├── includes/
│   ├── checker_bonus.h
│   └── push_swap.h
├── main.c
├── srcs/
│   ├── checker/
│   │   ├── checker_exec_bonus.c
│   │   └── checker_read_bonus.c
│   ├── operations/
│   │   ├── op_log.c
│   │   ├── push.c
│   │   ├── reverse_rotate.c
│   │   ├── rotate.c
│   │   └── swap.c
│   ├── sort/
│   │   ├── sort_adaptative.c
│   │   ├── sort_chunk.c
│   │   ├── sort_cost.c
│   │   ├── sort_greedy.c
│   │   ├── sort_init.c
│   │   ├── sort_insertion.c
│   │   ├── sort_move.c
│   │   ├── sort_print_bench.c
│   │   ├── sort_radix.c
│   │   ├── sort_small.c
│   │   └── sort_strategy.c
│   └── utils/
│       ├── libft_utils/
│       ├── parser_utils/
│       └── stack_utils/
└── tester.sh
```

The main responsibilities of these parts are:

* `main.c` initializes the stacks and strategy information, parses the input,
  calculates the initial disorder and starts the selected sorting strategy.
* `checker_bonus.c` and `srcs/checker/` implement the bonus `checker` program.
* `srcs/operations/` contains the eleven Push_swap operations and the centralized
  operation counter/output logic.
* `srcs/sort/` contains the four sorting strategies, the shared cost-driven
  insertion engine, adaptive selection and benchmark output.
* `srcs/utils/parser_utils/` validates and converts the program arguments.
* `srcs/utils/stack_utils/` creates, indexes, inspects and frees the stacks.
* `srcs/utils/libft_utils/` contains the utility functions required by the
  project.
* `tester.sh` provides additional tests for correctness, errors, stress cases
  and memory handling.
* `PROJECT_REVIEW.md` documents the audit, the algorithms and the measured
  results in detail.

## Stack representation

The two stacks are represented as linked lists.

Each node stores:

* the original integer value;
* its sorting index;
* a pointer to the next node.

The sorting index represents the position that a value would occupy in the
fully sorted stack.

For example:

```text
Values:   42  -10  100   7
Indexes:   2    0    3   1
```

Using indexes allows the sorting algorithms to work independently of the
magnitude and sign of the original values.

The first node of each linked list represents the top of its stack.

## Disorder metric

The disorder metric is calculated before any Push_swap operation is executed.

It represents the fraction of pairs that appear in the wrong relative order:

```text
disorder = inverted_pairs / total_pairs
```

For every pair of positions `i < j`, the pair is considered inverted when:

```text
a[i] > a[j]
```

The number of possible pairs is:

```text
n * (n - 1) / 2
```

The resulting value is between `0` and `1`:

* `0` means that the input is already sorted;
* `1` means that the input is in completely descending order;
* intermediate values represent partially disordered inputs.

The metric is stored as a floating-point value so that the division does not
lose its fractional part.

## Algorithm and technical choices

Every strategy works on the *sorting index* of each value instead of the value
itself. The index of a node is the position that its value would occupy in the
fully sorted stack, so the indexes always form a permutation of `0 .. n - 1`.

Three of the four strategies share the same final step, called here the
**cost-driven insertion engine** (`srcs/sort/sort_cost.c` and
`srcs/sort/sort_move.c`). It is described first because the strategies are
easier to read once it is known.

### The cost-driven insertion engine

The engine assumes that stack `a` is *circularly sorted*: reading it from the
top and wrapping around at the bottom gives the values in ascending order, with
exactly one descent. A stack that is fully sorted is a particular case of this.

While stack `b` is not empty:

1. For every element of `b`, compute where it would have to be inserted in `a`
   so that `a` stays circularly sorted. That place is always the position of the
   smallest value of `a` that is greater than the element, or the position of the
   minimum of `a` when the element is greater than everything.
2. Convert both positions into *signed* rotation counts. A positive count means
   `ra` or `rb`, a negative count means `rra` or `rrb`, and the shorter of the
   two directions is always chosen.
3. The cost of a candidate is `max(|rot_a|, |rot_b|)` when both rotations go in
   the same direction, because `rr` and `rrr` move both stacks with a single
   operation, and `|rot_a| + |rot_b|` otherwise.
4. Execute the cheapest candidate, using `rr`/`rrr` for the common part, and
   push it with `pa`.

When `b` is empty, `a` is circularly sorted, so a final rotation in the shorter
direction brings the minimum back to the top.

Because the cost of a candidate is never smaller than its own `b` rotation, a
candidate whose `b` rotation is already greater than or equal to the best cost
found so far can be skipped without computing anything else. This pruning does
not change the emitted sequence, only the time the program needs to compute it.

### Simple strategy — `O(n²)`

The simple strategy is an insertion sort adapted to two stacks.

1. Walk stack `a` once and keep the elements that form an increasing run when
   read from the top, that is, every element larger than all the elements seen
   before it. Those elements are kept in `a` with `ra`; all the others are moved
   to `b` with `pb`. The walk stops after the last element that has to be moved,
   so an input that is already almost ordered generates almost no operations.
2. What is left in `a` is an increasing sequence, possibly rotated, therefore
   circularly sorted.
3. Insert the elements back one by one, **in the order they appear in `b`**,
   each one rotating `a` in the shorter direction until it fits.

Step 3 does not look for the cheapest element, so a single insertion can cost a
number of rotations proportional to the current size of `a`. Repeating it for
every element gives the `O(n²)` upper bound required for this class. The same
property makes the strategy very cheap on nearly sorted inputs, where only a few
elements ever reach `b`.

### Medium strategy — `O(n * sqrt(n))`

The medium strategy distributes the values into `b` using a moving index window
and then finishes with the cost-driven insertion engine.

The width of the window is proportional to the square root of the input size:

```text
chunk_size = floor(sqrt(n)) * 5
```

The factor `5` is not arbitrary: it was chosen by measuring the total operation
count for factors between `1` and `14` on the same fixed inputs, and `5` gave the
lowest averages for both 100 and 500 values. Any constant factor keeps the number
of chunks proportional to `sqrt(n)`, so the complexity class is unaffected.

While `a` holds more than three elements:

1. Scan `a` and locate the first and the last element whose index is below the
   upper bound of the window. Rotate towards whichever of the two is closer,
   using `ra` or `rra`.
2. Push that element with `pb`.
3. If its index belongs to the lower half of the window, rotate `b` once with
   `rb`, so small indexes sink towards the bottom of `b` and large indexes stay
   near the top.
4. Move the window up by one and repeat.

The three values left in `a` are sorted directly, and the cost-driven insertion
engine empties `b`.

With a window of width `k`, one element is found after `O(n / k)` rotations on
average, so the distribution phase costs `O(n² / k)` operations, while the window
keeps every element of `b` inside a band of `O(k)` positions, bounding the
insertion phase by `O(n * k)`. With `k = Θ(sqrt(n))` both terms meet at:

```text
O(n * sqrt(n))
```

### Complex strategy — `O(n log n)`

The complex strategy is a binary LSD radix sort applied to the sorting indexes.

For each bit, from the least significant to the most significant:

1. Inspect the current bit of every index in stack `a`.
2. Push indexes whose bit is `0` to stack `b` with `pb`.
3. Rotate indexes whose bit is `1` in stack `a` with `ra`.
4. Return every value from `b` to `a` with `pa`.
5. Continue with the next bit.

Because the indexes are in the range `[0, n - 1]`, they require exactly
`ceil(log₂(n))` bits, and using indexes instead of the original values prevents
the number of passes from depending on values such as `INT_MIN` or `INT_MAX`.

Each pass emits exactly `n` operations for the `pb`/`ra` decisions plus one `pa`
per pushed element, so the total is:

```text
total = bits * n + Σ zeros(bit)
```

This value depends only on `n`, never on the order of the input. For 100 values
it is always `1084` operations and for 500 values it is always `6784`. That is
the reason why the radix strategy is a very predictable `O(n log n)` algorithm
but is not the one used by default for these sizes.

The strategy also stops early if the stack becomes sorted before the last pass.

### Adaptive strategy

The adaptive strategy is the default. It is the design of the group and is not
required to be one of the named algorithms, but it must respect the complexity
target of each disorder regime.

```text
n <= 5                  -> dedicated small-stack sort
disorder < 0.20         -> run insertion            (O(n²) bound)
0.20 <= disorder < 0.50 -> chunk insertion          (O(n * sqrt(n)) bound)
disorder >= 0.50        -> cost-driven insertion    (O(n log n) measured)
```

#### Low disorder

Below `0.20`, fewer than one fifth of the pairs are inverted, so most of the
stack already forms a long increasing run. The simple strategy keeps that run in
place and only reinserts the few elements that break it, which costs far less
than any general-purpose algorithm while staying inside the `O(n²)` bound.

#### Medium disorder

Between `0.20` and `0.50`, there is still exploitable local order but a
quadratic reinsertion becomes too expensive. The chunk distribution bounds the
work by `O(n * sqrt(n))`.

#### High disorder

At or above `0.50`, the input offers little usable structure, so the whole stack
is partitioned into `b` in a single sweep and rebuilt with the cost-driven
insertion engine.

The partition sweep keeps the highest third of the remaining indexes in `a` and
pushes the rest, sending the lowest third to the bottom of `b` with `rb`. Since
each sweep removes about two thirds of the remaining elements, there are
`O(log n)` sweeps and the whole distribution costs `O(n)` operations.

The reinsertion phase performs `n` insertions. Its theoretical worst case is
`O(n)` rotations for a single insertion, but choosing the globally cheapest
candidate at every step keeps the measured total at about `n * log₂(n)`:

| n | runs | operations (average) | n * log₂(n) | ratio |
|---:|---:|---:|---:|---:|
| 100 | 16 | 562 | 664 | 0.85 |
| 500 | 14 | 4094 | 4483 | 0.91 |
| 1000 | 15 | 9748 | 9966 | 0.98 |

The ratio grows slowly and stays below one over a tenfold increase of `n`, which
is the practical argument for the `O(n log n)` target of this regime. The bound
is an average-case one; it is stated as measured, not as a proven worst case.
Measured on the same inputs, the chunk method gives ratios of `0.94`, `1.05` and
`1.07`, growing faster as expected from `O(n * sqrt(n))`.

#### Small inputs

For five elements or fewer, a single inversion changes the measured disorder a
lot, so every strategy delegates to the same dedicated routine. It moves the
minimum to the top, pushes it to `b`, sorts the remaining three with an explicit
case analysis and pushes everything back. Its worst cases are `1` operation for
two values, `2` for three, `6` for four and `10` for five.

## Complexity summary

| Strategy | Internal method | Operation complexity | Auxiliary space |
|---|---|---:|---:|
| Simple | run extraction + sequential insertion | `O(n²)` | `O(1)` |
| Medium | moving chunk window + cost insertion | `O(n * sqrt(n))` | `O(1)` |
| Complex | binary LSD radix on indexes | `O(n log n)` | `O(1)` |
| Adaptive | one of the three, chosen by disorder | depends on disorder | `O(1)` |

The linked-list stacks themselves require `O(n)` total storage. The auxiliary
space column refers to additional storage used by the sorting strategies: no
strategy allocates anything beyond the stack nodes created while parsing.

## Performance targets

The subject defines the following operation-count targets:

| Input size | Minimum requirement | Good performance | Excellent performance |
|---:|---:|---:|---:|
| 100 numbers | fewer than 2000 | fewer than 1500 | fewer than 700 |
| 500 numbers | fewer than 12000 | fewer than 8000 | fewer than 5500 |

Measured results over 100 random sets per configuration, all verified with
`checker_linux`:

| Input size | Strategy | Minimum | Maximum | Average | Rating |
|---:|---|---:|---:|---:|---|
| 100 | default (adaptive) | 530 | 676 | 599 | excellent |
| 100 | `--simple` | 1241 | 1605 | 1443 | minimum requirement |
| 100 | `--medium` | 566 | 682 | 631 | excellent |
| 100 | `--complex` | 1084 | 1084 | 1084 | good |
| 500 | default (adaptive) | 3748 | 5006 | 4312 | excellent |
| 500 | `--simple` | 29410 | 35026 | 32130 | quadratic by design |
| 500 | `--medium` | 4244 | 5031 | 4645 | excellent |
| 500 | `--complex` | 6784 | 6784 | 6784 | good |

The default behaviour of the program reaches the excellent range for both sizes.
Forcing `--simple` on 500 values intentionally goes far above the graded limits:
that is the point of having a quadratic strategy available for comparison.

Results vary according to the input order and selected strategy. Tests should
therefore use multiple random sets rather than relying on a single execution.

## Suggested tests

The program should be tested with:

* no arguments;
* one value;
* two values in both possible orders;
* every permutation of three and five values;
* already sorted inputs;
* reverse-sorted inputs;
* negative and positive values;
* `INT_MIN` and `INT_MAX`;
* duplicated values;
* non-numeric values;
* empty strings;
* values outside the `int` range;
* each strategy selector;
* selectors in different argument positions;
* the `--bench` flag;
* random sets of 100 and 500 values;
* repeated stress tests.

The included tester can be executed with:

```sh
chmod +x tester.sh
./tester.sh
```

It also accepts a mode:

```sh
./tester.sh --quick
./tester.sh --invalid
./tester.sh --performance
./tester.sh --stress
./tester.sh --bonus
./tester.sh --valgrind
./tester.sh --all
```

The tester builds the project itself, picks the best checker available
(`checker_linux`, `checker_Mac`, the bonus `checker` or an internal reference)
and returns a non-zero exit status when any check fails.

## Bonus

The bonus part is the `checker` program:

```sh
make bonus
ARG="3 2 1"; ./push_swap $ARG | ./checker $ARG
```

It reads the input stack from its arguments, using exactly the same parser as
`push_swap`, then reads operations from the standard input, one per line, and
executes them without printing anything. When the input ends it writes `OK` if
stack `a` is sorted and stack `b` is empty, and `KO` in every other case. An
unknown or badly formatted instruction, like an empty line or a trailing space,
writes `Error` on the standard error and stops.

Strategy selectors are rejected by the checker, since it does not sort anything.

Memory errors and leaks can be checked with Valgrind:

```sh
ARG="4 67 3 87 23"
valgrind --leak-check=full --show-leak-kinds=all \
	./push_swap $ARG
```

Error paths should also be tested:

```sh
valgrind --leak-check=full --show-leak-kinds=all \
	./push_swap 1 2 two 3
```

## Contributions

Both learners participated in the review, testing and final validation of the
complete project and are able to explain and defend every part of the code.

### dieandra

* Implementation of `main.c` and the main program flow.
* Argument parsing and validation.
* Parser utility functions.
* Stack management and general utility functions.
* Input conversion, duplicate detection and integer-limit validation.

### marcde-c

* Implementation of all Push_swap operations.
* Centralized operation output and benchmark counting.
* Implementation of the simple sorting strategy.
* Implementation of the chunk-based medium strategy.
* Implementation of the binary radix strategy.
* Implementation of the adaptive strategy and strategy selection.
* Sorting-related benchmark output.

### Work completed together

* Definition and review of the adaptive disorder thresholds.
* Testing of valid inputs, error cases and memory handling.
* Review and debugging of the complete project.
* Validation of the generated operation sequences with the checker.
* Documentation and preparation for the defense.

## Resources

Useful resources for this project:

* The 42 `push_swap` subject.
* The 42 Norm and `norminette` documentation.
* C documentation about linked lists, integer limits and bitwise operations.
* Donald Knuth, *The Art of Computer Programming, Volume 3: Sorting and
  Searching*.
* Robert Sedgewick and Kevin Wayne, *Algorithms*, sections about radix sorting.
* Valgrind documentation for memory testing.
* Manual pages for:

  * `read`
  * `write`
  * `malloc`
  * `free`
  * `exit`

The manual pages can be opened with:

```sh
man 2 read
man 2 write
man 3 malloc
man 3 free
man 3 exit
```

## AI Usage

AI tools were used only as study and review support during the development of
this project.

They helped with:

* understanding concepts related to sorting algorithms and complexity;
* clarifying parts of the subject and expected program behavior;
* reviewing some technical explanations used in the documentation;
* suggesting test cases and edge cases;
* organizing tests used to validate the program.

The algorithms, source code, technical decisions, debugging and implementation
were completed by the group.

The final code was written, reviewed, understood and tested by `marcde-c` and
`dieandra`.
