*This project has been created as part of the 42 curriculum by twalter, rulrich.*

# 🔀 Push_Swap by twalter & rulrich

1 23 3 17 5 6 7 8 9 10 11 12 25 2 15 18 30 16 19 20 21 22 14 35 39 26 27 28 29 34 31 13 40 4 24 49 46 38 32 33 41 42 43 50 55 36 60 45 47 61 51 52 53 54 69 44 37 73 70 57 56 66 63 64 68 62 67 84 48 59 71 72 58 74 75 76 77 78 79 65 89 82 92 90 80 86 87 88 81 85 91 83 93 94 95 96 97 100 99 98 101 105 103 104 114 106 107 108 124 119 111 116 102 112 118 132 130 120 110 128 113 136 123 109 125 129 122 121 140 117 131 115 133 134 144 154 137 126 127 138 145 142 143 147 141 146 135 148 151 150 158 152 153 139 155 156 157 166 159 160 161 149 163 164 165 169 167 168 162 170 171 172 180 177 174 176 173 178 179 175 181 186 183 184 185 201 187 188 189 190 191 211 193 196 200 206 197 198 199 195 182 202 217 204 216 194 207 208 209 210 205 212 213 214 215 192 224 203 219 220 218 222 223 227 249 226 221 228 229 230 231 232 244 234 238 236 233 235 239 254 241 242 247 237 245 246 243 248 263 250 252 251 253 225 255 256 257 258 269 270 259 262 240 264 290 266 267 268 261 277 285 272 265 286 260 276 275 278 279 287 281 282 288 284 271 273 280 297 289 274 291 292 303 294 295 300 283 298 299 302 301 318 293 304 305 306 313 308 309 315 307 312 296 314 310 316 332 311 319 320 329 325 323 322 324 321 327 340 326 328 339 317 331 334 335 349 337 346 345 330 341 342 357 336 356 338 359 348 350 363 343 352 353 365 355 333 351 354 347 375 344 362 361 364 358 371 367 368 369 370 366 372 379 360 382 376 377 380 373 378 381 374 383 384 390 386 398 388 389 385 405 392 393 391 395 396 397 399 387 400 401 410 403 404 394 417 407 408 409 424 411 412 416 421 414 413 406 418 419 420 429 422 423 402 436 439 427 440 415 430 441 445 433 428 435 425 437 448 426 434 447 431 443 446 432 444 438 442 449 470 451 452 453 463 455 456 466 458 459 450 461 462 454 465 464 457 467 468 480 460 472 471 482 474 475 494 477 478 498 469 481 473 493 484 476 486 485 488 499 490 500 492 483 479 495 496 497 487 491 489


## Description

`push_swap` is a sorting project from the 42 curriculum. Its goal is to sort a list of unique integers in ascending order on **stack A**, using an auxiliary **stack B** and a restricted set of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`). The program aims to sort the input using as few operations as possible.

<br>

### Files in the project folder

| File / Directory | Owner | Description |
| :--- | :---: | :--- |
| `push_swap.c` | **twalter** | Program entry point, error handling, and memory cleanup. |
| `push_swap.h` | **Both** | Data structures (`t_node`, `t_mode`, `t_algo`) and function prototypes. |
| `arguments.c` | **twalter** | CLI flag and integer argument parsing. |
| `node_functions.c` | **twalter** | Node creation, duplicate check and disorder calculation. |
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
| `helper` | `int` | Auxiliary integer field used during sorting and indexing operations. |

<br>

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

<details>
    <summary>Details: Circular double-linked list</summary>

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
		+value : 1
		+helper : 0
		+bottom : *Node2
	}

	class Node2 {
		+top : *Node1
		+value : 2
		+helper : 0
		+bottom : *Node3
	}

	class Node3 {
		+top : *Node2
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
| `compute_disorder` | Calculates a normalized disorder metric in $[0.0, 1.0]$ by comparing all element pairs ($\frac{\text{inversions}}{\text{total\_pairs}}$) to guide algorithm selection. |

<br>

### Adaptive Strategy

When `--adaptive` (or no strategy flag) is used, the program computes the initial `disorder` ratio ($0.0$ = already sorted, $1.0$ = completely reversed) via `compute_disorder` and selects the sorting strategy accordingly:

| Disorder Range | Selected Strategy | Target Time Complexity |
| :--- | :--- | :---: |
| `disorder < 0.2` | **Simple** | $O(n^2)$ |
| `0.2 <= disorder < 0.5` | **Medium** | $O(n\sqrt{n})$ |
| `disorder >= 0.5` | **Complex** | $O(n \log n)$ |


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

<br>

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
| `node_functions.c` | Node creation, duplicate check, and disorder calculation. |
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

