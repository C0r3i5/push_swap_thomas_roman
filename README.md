*This project has been created as part of the 42 curriculum by twalter, rulrich.*

# 🔀 Push_Swap by twalter & rulrich

## Description

`push_swap` is a sorting project from the 42 curriculum. Its goal is to sort a list of unique integers in ascending order on **stack A**, using an auxiliary **stack B** and a restricted set of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`). The program aims to sort the input using as few operations as possible.

<br>

### Files in the project folder

| File / Directory | Owner | Description |
| :--- | :---: | :--- |
| `push_swap.c` | **twalter** | Program entry point, error handling, and memory cleanup. |
| `push_swap.h` | **Both** | Data structures (`t_node`, `t_mode`, `t_algo`) and function prototypes. |
| `arguments.c` | **twalter** | CLI flag and integer argument parsing. |
| `node_functions.c` | **twalter** | Node creation, duplicate check, disorder calculation, and list healing. |
| `stack_operations_1.c` – `stack_operations_4.c` | **twalter** | Core stack operations (`sa`, `sb`, `ss`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`, `pa`, `pb`). |
| `stack_operations_utils.c` | **Both** | Helper utilities for stack manipulation and pointer updates. |
| `sort_selector.c` | **twalter** | Adaptive strategy resolution and sort dispatching. |
| `sort_run_simple.c` | **Both** | $O(n^2)$ sorting algorithm implementation. |
| `sort_run_medium.c` | **rulrich** | $O(n\sqrt{n})$ sorting algorithm implementation. |
| `sort_run_medium_utils.c` | **rulrich** | Helper functions for the medium sorting strategy. |
| `sort_run_complex.c` | **twalter** | $O(n \log n)$ sorting algorithm implementation. |
| `bench.c` | **twalter** | Benchmark metrics output formatting to `stderr`. |
| `Makefile` | **twalter** | Build rules for `push_swap` and `ft_printf`. |
| `README.md` | **Both** | Project documentation and usage guide. |
| `ft_printf/` | **Both** | Custom `ft_printf` and `libft` libraries. |

<br>

### Key Features

| Strategy | Algorithm | Description |
|---|---|---|
| **Simple** | Selection-sort adaptation | Started as a bubble-sort adaptation and was later optimized into a minimum-extraction strategy, reducing unnecessary stack operations. |
| **Medium** | Rank-based sliding-window chunk sort | Started with a basic chunk-sorting approach and developed it into a rank-based sliding-window strategy. The input values are normalized to ranks, then distributed from stack A to stack B using a window of approximately √n ranks. Smaller ranks are rotated toward the bottom of B to form an hourglass-like layout. Finally, the maximum rank is repeatedly brought to the top of B and pushed back to A. |
| **Complex** | Binary LSD radix sort | Assigns each value a normalized rank, then processes its bits from least significant to most significant. For each bit, elements with a 0 are pushed to stack B, while elements with a 1 are rotated in stack A. The elements in B are then pushed back to A. |
| **Adaptive** *(default)* | Disorder-based strategy selection | Measures the initial disorder of stack A and selects a sorting strategy accordingly. |
| **Benchmark mode** | | The optional `--bench` flag reports the input disorder, selected strategy, and operation counts to `stderr`. |

<br>

## Program Flow
<br>
<details>
<summary>Show program flow</summary>

```mermaid
flowchart TD
    Start(["Start"]) --> Args{"Arguments provided?"}
    Args -->|No| ExitNoArgs(["Exit"])
    Args -->|Yes| Parse["Parse arguments and build stack A"]

    Parse --> Valid{"Input valid?"}
    Valid -->|No| Error["Print Error"]
    Error --> CleanupError["Free allocated memory"]
    CleanupError --> ExitError(["Exit with error"])

    Valid -->|Yes| Empty{"Stack A empty?"}
    Empty -->|Yes| ExitEmpty(["Exit"])
    Empty -->|No| Sort["start_sort"]

    subgraph Sorting["Sorting"]
        Sort --> Disorder["Compute disorder"]
        Disorder --> Resolve["Resolve strategy"]
        Resolve --> Skip{"Already sorted or fewer than 2 elements?"}

        Skip -->|Yes| Done["Sorting complete"]
        Skip -->|No| Small{"2–5 elements?"}

        Small -->|Yes| Special["Use small-stack sort"]
        Small -->|No| Selected{"Selected strategy"}

        Selected -->|Simple| Simple["Selection-sort adaptation"]
        Selected -->|Medium| Medium["Rank-based sliding-window chunk sort"]
        Selected -->|Complex| Complex["Binary LSD radix sort"]

        Special --> Done
        Simple --> Done
        Medium --> Done
        Complex --> Done
    end

    Done --> Bench["Call print_bench"]
    Bench --> Cleanup["Free stacks A and B"]
    Cleanup --> ExitSuccess(["Exit"])

    classDef decision fill:#fff3cd,stroke:#b8860b,color:#222
    classDef process fill:#e8f1fb,stroke:#4a78a8,color:#222
    classDef terminal fill:#e6f4ea,stroke:#4f8a5b,color:#222
    classDef error fill:#fde8e7,stroke:#c0392b,color:#222

    class Args,Valid,Empty,Skip,Small,Selected decision
    class Parse,Disorder,Resolve,Special,Simple,Medium,Complex,Bench,Cleanup,CleanupError,Error process
    class Start,ExitNoArgs,ExitEmpty,ExitError,ExitSuccess terminal
```

</details>

<br>

## Algorithm and Data Structure

### Linked lists


### List

Both stacks (`A` and `B`) are implemented as **circular doubly-linked lists** (`t_node`), managed alongside stack metadata inside the `t_mode` configuration struct.


#### Node Structure (`t_node`)

| Field | Type | Description |
| :--- | :--- | :--- |
| `value` | `int` | Signed integer value stored in this node. |
| `top` | `struct s_node *` | Pointer to the previous node (`head->top` points to the tail; self-referencing when single-node). |
| `bottom` | `struct s_node *` | Pointer to the next node (`tail->bottom` points to the head; self-referencing when single-node). |
| `position` | `size_t` | 0-based index of this node's position from the top of the stack (`0` = head). |
| `helper` | `int` | Auxiliary integer field used during sorting and indexing operations. |

#### Program State Structure (`t_mode`)

| Field | Type | Description |
| :--- | :--- | :--- |
| `sa`, `sb`, `ss` | `size_t` | Operation counters for swap moves (`sa`, `sb`, and simultaneous `ss`). |
| `pa`, `pb` | `size_t` | Operation counters for push moves between stacks `A` and `B`. |
| `ra`, `rb`, `rr` | `size_t` | Operation counters for upward rotate moves (`ra`, `rb`, and simultaneous `rr`). |
| `rra`, `rrb`, `rrr` | `size_t` | Operation counters for reverse rotate moves (`rra`, `rrb`, and simultaneous `rrr`). |
| `disorder` | `double` | Normalized measure in $[0.0, 1.0]$ indicating how unsorted the initial input is. |
| `algo` | `t_algo` | Sorting algorithm requested by the user (or adaptive default). |
| `used_algo` | `t_algo` | Sorting algorithm that was actually executed. |
| `bench_active` | `int` | Flag indicating whether benchmark output mode is enabled (`non-zero` = active). |
| `head_a`, `head_b` | `t_node *` | Pointers to the top (head) nodes of stack `A` and stack `B`. |
| `size_a`, `size_b` | `size_t` | Current number of elements in stack `A` and stack `B`. |

<br>
<br>

**Why a circular doubly-linked list?**
- **O(1) rotations:** `ra`/`rb` (`head = head->bottom`) and `rra`/`rrb` (`head = head->top`) only move the head pointer without traversing the list to find the tail.
- **O(1) push, swap, and append:** `pa`/`pb`, `sa`/`sb`, and `append_unique` only relink a fixed number of pointers using `head->top` as the tail, avoiding array shifts or tail searches.

<br>
<br>

<details>
    <summary>Details: Circular double-linked list (Diagram 1)</summary>

```mermaid
classDiagram
	direction LR

	class mode {
		+head_a : *Node1
		+head_b : NULL
		+size_a : 3
		+size_b : 0
	}

	class Node1 {
		+top : *Node3
		+position : 0
		+value : 1
		+helper : 0
		+bottom : *Node2
	}

	class Node2 {
		+top : *Node1
		+position : 1
		+value : 2
		+helper : 0
		+bottom : *Node3
	}

	class Node3 {
		+top : *Node2
		+position : 2
		+value : 3
		+helper : 0
		+bottom : *Node1
	}

	mode --> Node1 : head_a

	Node1 --> Node2 : bottom
	Node2 --> Node1 : top

	Node2 --> Node3 : bottom
	Node3 --> Node2 : top

	Node1 --> Node3 : top
	Node3 --> Node1 : bottom
```

</details>



<br>
<br>


**Core List & Metric Operations:**

| Function | Description |
| :--- | :--- |
| `new_node` | Allocates a standalone self-referencing node (`top = node`, `bottom = node`, `position = 0`). |
| `find_dub` | Traverses the circular ring to detect duplicate values before insertion. |
| `append_unique` | Validates uniqueness via `find_dub` ($O(n)$), links a new node at the tail (`head_a->top`) in $O(1)$, assigns its `position`, and increments `size_a`. |
| `heal_node_list` | Re-indexes all `position` fields (`0` to `size - 1`) and synchronizes the stack `size` counter after structural stack modifications. |
| `compute_disorder` | Calculates a normalized disorder metric in $[0.0, 1.0]$ by comparing all element pairs ($\frac{\text{inversions}}{\text{total\_pairs}}$) to guide algorithm selection. |

<br>
<br>

### Adaptive Strategy

When `--adaptive` (or no strategy flag) is used, the program computes the initial `disorder` ratio ($0.0$ = already sorted, $1.0$ = completely reversed) via `compute_disorder` and selects the sorting strategy accordingly:

| Disorder Range | Selected Strategy | Target Time Complexity |
| :--- | :--- | :---: |
| `disorder < 0.2` | **Simple** | $O(n^2)$ |
| `0.2 <= disorder < 0.5` | **Medium** | $O(n\sqrt{n})$ |
| `disorder >= 0.5` | **Complex** | $O(n \log n)$ |


<br>
<br>


## Instructions

## Build

To compile the program use the provided makefile and the command

	make

This command compiles the program and creates the push_swap binary.
Same as

	make all

and

	make push_swap

To clean the folder and delete the created .o files use

	make clean

To clean also the created binary and .a files use

	make fclean

To clean and recreate with one command use

	make re

<br>
<br>

## Usage

Run `push_swap` with a list of integers (as separate arguments or a single quoted string):

```bash
./push_swap 2 1 3 6 5 8
./push_swap "2 1 3 6 5 8"
```

<br>

### Strategy & Benchmark Flags

- `--adaptive` *(default)*: Selects the strategy automatically based on the initial disorder.
- `--simple`: Forces the O(n²) algorithm.
- `--medium`: Forces the \(O(n\sqrt{n})\) algorithm.
- `--complex`: Forces the \(O(n \log n)\) algorithm.
- `--bench`: Prints disorder, selected strategy, total operation count, and individual operation counts to `stderr`.

<br>

```bash
./push_swap --medium 4 67 3 87 23
./push_swap --bench 4 67 3 87 23
./push_swap --bench --complex "4 67 3 87 23"
```

<br>

### Evaluation & Benchmark Tests

**Verify sorting correctness with the checker (forcing a specific strategy):**
```bash
ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
```
<br>

**Count total operations on large inputs (100 and 500 random numbers):**
```bash
# 100 random numbers
shuf -i 0-9999 -n 100 > args.txt; ./push_swap $(cat args.txt) | wc -l

# 500 random numbers
shuf -i 0-9999 -n 500 > args.txt; ./push_swap $(cat args.txt) | wc -l
```

<br>

**Run with `--bench` enabled (verify via checker on `stdout` while capturing metrics from `stderr`):**
```bash
shuf -i 0-9999 -n 500 > args.txt
./push_swap --bench $(cat args.txt) 2> bench.txt | ./checker_linux $(cat args.txt)
cat bench.txt
```
<br>

Example `bench.txt` output:
```text
[bench] disorder:  49.93%
[bench] strategy:  Adaptive / O(n√n)
[bench] total_ops: 7997
[bench] sa:  0  sb:  0  ss:  0  pa:  500  pb:  500
[bench] ra:  4840  rb:  1098  rr:  0  rra:  0  rrb:  1059  rrr:  0
```

<br>


**Pipe operations to the checker while saving benchmark metrics on a small input:**
```bash
ARG="4 67 3 87 23"; ./push_swap --bench --adaptive \(ARG 2> bench.txt \vert{} ./checker_linux\)ARG
cat bench.txt
```

**Error management tests (must print `Error` to `stderr`):**
```bash
./push_swap --adaptive 0 one 2 3
./push_swap --simple 3 2 3
```


## Resources





### Use of AI
All code and architectural decisions were written and made by us. AI (**Google Gemini** and **DuckAI**) was used strictly in an advisory, read-only role, never to generate the complete solution, and every suggestion was critically reviewed, tested, and discussed between us so that we fully understand and take responsibility for every line of code.

Specifically, AI assisted with:
- Explaining C concepts and answering questions that remained unclear after discussing them with peers
- Suggesting ideas for unit tests and edge-case testing
- Translating and proofreading documentation (Doxygen comments and `README.md`)
- Assisting with the Mermaid diagrams in `README.md`


<br>

### Used Resources:
- Peers
- Stackoverflow
- [FT_PS_Tester](https://github.com/italoalmeida0/ft_ps_tester)
- [Gemini](https://gemini.google.com/app)
- [DUCK AI](https://duck.ai/)

<br>

### Files in the project folder

| File / Directory | Description |
| :--- | :--- |
| `push_swap.c` | Program entry point, error handling, and memory cleanup. |
| `push_swap.h` | Data structures (`t_node`, `t_mode`, `t_algo`) and function prototypes. |
| `arguments.c` | CLI flag and integer argument parsing. |
| `node_functions.c` | Node creation, duplicate check, disorder calculation, and list healing. |
| `stack_operations_1.c` – `stack_operations_4.c` | Core stack operations (`sa`, `sb`, `ss`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`, `pa`, `pb`). |
| `stack_operations_utils.c` | Helper utilities for stack manipulation and pointer updates. |
| `sort_selector.c` | Adaptive strategy resolution and sort dispatching. |
| `sort_run_simple.c` | $O(n^2)$ sorting algorithm implementation. |
| `sort_run_medium.c` | $O(n\sqrt{n})$ sorting algorithm implementation. |
| `sort_run_medium_utils.c` | Helper functions for the medium sorting strategy. |
| `sort_run_complex.c` | $O(n \log n)$ sorting algorithm implementation. |
| `bench.c` | Benchmark metrics output formatting to `stderr`. |
| `Makefile` | Build rules for `push_swap` and `ft_printf`. |
| `README.md` | Project documentation and usage guide. |
| `ft_printf/` | Custom `ft_printf` and `libft` libraries. |

