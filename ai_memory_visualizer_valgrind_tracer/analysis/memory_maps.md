# Memory Maps: Key Execution Points (Corrected)

*Source: key_execution_points.xlsx, final corrected version. Programs: stack_example.c, aliasing_example.c, heap_example.c, crash_example.c.*

## 1. Terms used in this report

**Stack memory.** Holds function parameters and local variables. A frame is created when a function is called and destroyed (popped) when it returns, so every stack object lives exactly as long as its call. After the pop its variables are dead, and any pointer into that frame would dangle. On a typical x86-64 system the stack grows toward lower addresses, so a newer frame sits at a lower address than the frame that called it.

**Heap memory.** Holds blocks obtained with `malloc`. A block lives from the `malloc` call until `free` is called on it, or until the process ends. It is not tied to any function, so it can outlive the frame that allocated it. Heap blocks are labelled H1, H2, and so on, in order of allocation, restarting in each program.

**Read-only data.** String literals such as `enter` and `Alice` live here for the whole program. This is neither stack nor heap. A pointer parameter such as `label` or `name` is a stack variable that holds the address of read-only data.

**Aliases.** Two pointers are aliases when they hold the same address and so refer to the same object. A pointer and the variable whose address it holds are also aliases. Two variables that merely hold equal values (for example `int y = x;`) are copies, not aliases.

## 2. stack_example.c

A stack-only program: nothing is allocated on the heap.

### Stack frames and local variables

| Function | Frame holds | Created | Popped |
|---|---|---|---|
| main | no local variables | L32-33, entry | L36, return |
| walk_stack(depth, 3) | depth, max_depth = 3, marker = depth * 10 (created at L21) | L35 (depth 0), L26 (depth 1 to 3) | L30, return |
| dump_frame(label, depth) | label, depth, local_int = 100 + depth, local_buf[16], p_local | L22 (enter) or L28 (exit) | L17, return |

State at the deepest point, while `walk_stack(3)` runs (newer frames at lower addresses):

```
STACK
main            (no locals)
walk_stack(0)   depth=0  max_depth=3  marker=0
walk_stack(1)   depth=1  max_depth=3  marker=10
walk_stack(2)   depth=2  max_depth=3  marker=20
walk_stack(3)   depth=3  max_depth=3  marker=30
HEAP
(empty)
```

While a `dump_frame` call runs, its frame is the newest one, below `walk_stack(3)`. Each `walk_stack` frame has its own `depth` and `marker`. The names repeat, but the objects are separate, so changing one does not affect the others.

The frame of the first call, `dump_frame("enter", 0)` (L22):

- `label` holds the address of the literal `enter` (read-only data). `depth` is 0, copied from `walk_stack`'s `depth`.
- `local_int` = 100 + depth = 100 (L5).
- `local_buf[16]` is uninitialized at entry. L9 sets `local_buf[0]` to `'A'` (`'A' + depth`) and L10 sets `local_buf[1]` to `'\0'`, so it holds `A` and the other 14 bytes stay uninitialized.
- `p_local` is uninitialized until L7 sets it to `&local_int`.

`dump_frame` is called 8 times (enter and exit at each depth). Every call runs the same steps with different values: at depth d, `local_int` = 100 + d and `local_buf` holds the letter `'A' + d` (A, B, C, D).

### Heap allocations

None.

### Pointers and aliases

- `p_local = &local_int` (L7): `*p_local` and `local_int` are the same object, so a write through one is seen through the other. Both live in the same `dump_frame` frame, so they die together at L17. Nothing dangles.
- `label` points into read-only data, which lasts the whole program. It is not an alias of any stack object.
- No function returns a pointer into its frame, and no pointer outlives the frame it points into.

### Lifetimes

| Object | Memory | Starts | Ends |
|---|---|---|---|
| main frame | stack | L32-33 | L36 |
| depth, max_depth (depth d) | stack | call of walk_stack(d), L35 or L26 | return, L30 |
| marker (depth d) | stack | L21 in walk_stack(d) | return, L30 |
| label, depth, local_int, local_buf, p_local | stack | call of dump_frame, L22 or L28 | return, L17 |
| literals `enter`, `exit` | read-only data | program start | program end |

At depth 3 the `if` on L25 is false, so the recursion stops with four `walk_stack` frames on the stack. Then the recursion is finishing and the stack is being emptied, one frame at a time, in the reverse order the frames were added: `walk_stack(3)` returns first and `walk_stack(0)` last. So `marker` at depth 3 dies first and `marker` at depth 0 dies last.

## 3. aliasing_example.c

### Stack frames and local variables

| Function | Frame holds | Created | Popped |
|---|---|---|---|
| main | a = NULL, b = NULL, n = 5 | L22-26, entry | L47, return |
| make_numbers(5) | n = 5 (a separate copy of main's n), i = 0, arr = NULL at entry | L30, call | L19, return |

### Heap allocations

| Block | Size | Allocated | Contents | Freed |
|---|---|---|---|---|
| H1 | 20 bytes (5 ints) | L12, `malloc(20)` | uninitialized at first, then {0, 11, 22, 33, 44} after the fill loop (L16-17) | L38, `free(a)` |

H1 has to outlive the frame of `make_numbers`, and it does: at L19 the frame is popped but H1 survives.

After `b = a` (L34):

```
STACK (main frame)
a = H1
b = H1
n = 5
HEAP
H1 (20 bytes): {0, 11, 22, 33, 44}
```

After `free(a)` (L38):

```
STACK (main frame)
a = H1   (dangling)
b = H1   (dangling)
n = 5
HEAP
H1 freed, returned to the allocator
```

### Pointers and aliases

- Inside `make_numbers`, `arr` = H1. At `return arr` (L19) the address is copied into `a` in main. `arr` dies with the frame, but H1 does not. After the return, `a` is the only pointer to H1, so it owns the block and is responsible for freeing it.
- `b = a` (L34): `a` and `b` both hold H1, so they alias the same 20-byte block. No data is copied. `b` is a non-owning alias.
- `free(a)` (L38) receives a copy of the address, so it cannot change `a` or `b`. H1 is freed, but both pointers still hold its old address, so both dangle.
- L42 reads `b[2]`: an invalid read of 4 bytes at offset 8 of H1. L44 writes `b[3] = 1234`: an invalid write of 4 bytes at offset 12. L45 reads `b[3]`: an invalid read at offset 12. These are use-after-free accesses, which are undefined behavior, so the values read are unspecified.
- No leak: H1 was freed, exactly once. `b` must not be freed again.

### Lifetimes

| Object | Memory | Starts | Ends |
|---|---|---|---|
| a, b, n (main) | stack | L22-26 | L47, return |
| n, i, arr (make_numbers) | stack | L30, call | L19, return |
| H1 | heap | L12, malloc | L38, free |

The variables `a` and `b` stay alive until L47, but the address they hold is valid only until L38. Between L38 and L47 each is a live variable holding an invalid address.

## 4. heap_example.c

### Stack frames and local variables

| Function | Frame holds | Created | Popped |
|---|---|---|---|
| main | alice = NULL, bob = NULL at entry | L44-47, entry | L71, return |
| person_new(name, age) | name, age, i = 0 (L12), len = 0 (L13), p (uninitialized until malloc returns at L14) | L51 (Alice), L52 (Bob) | L33, return |
| person_free_partial(p) | p = H1 | L69 | L42, return |

At entry of the Alice call, `name` holds the address of the literal `Alice` (read-only data) and `age` is 30. For the Bob call, `name` holds the address of the literal `Bob` and `age` is 41.

### Heap allocations

| Block | Size | Allocated | Contents | Freed |
|---|---|---|---|---|
| H1 | struct Person, typically 16 bytes | L14, first call | {name -> H2, age = 30} | L41, `free(p)` in person_free_partial |
| H2 | 6 bytes | L21, first call | `Alice\0` | never |
| H3 | struct Person, typically 16 bytes | L14, second call | {name -> H4, age = 41} | L67, `free(bob)` |
| H4 | 4 bytes | L21, second call | `Bob\0` | L66, `free(bob->name)` |

Each `person_new` call makes two separate allocations: the struct, then the name string. The `while` loop (L18-19) sets `len` to 5 for Alice and 3 for Bob, and the copy loop (L28-30) copies the characters plus the terminating NUL into the name block. The string is not part of the struct. The struct only holds a pointer to it.

After both `person_new` calls (before L66):

```
STACK (main frame)
alice = H1
bob   = H3
HEAP
H1: {name -> H2, age = 30}    H2: Alice\0
H3: {name -> H4, age = 41}    H4: Bob\0
```

Just before `main` returns (L71):

```
STACK (main frame)
alice = H1   (freed block)
bob   = H3   (freed block)
HEAP
H1 freed    H3 freed    H4 freed
H2: 6 bytes, still allocated, no pointer to it   <- leaked
```

### Pointers and aliases

- In `person_new`, `p` = H1 (L14) and `p->name` = H2 (L21). The pointer to H2 is stored inside a heap object, H1. At return (L33) the value of `p` is copied into `alice`. `p` dies with the frame, while H1 and H2 survive. The Bob call does the same with H3, H4 and `bob`.
- The `name` parameter points at the literal in read-only data. H2 is a separate copy of the characters, so `name` and H2 are not aliases.
- H2 has exactly one pointer to it: `H1.name`. It has no other alias.
- `person_free_partial(alice)` (L69): the parameter `p` = H1, so during the call `p` and `alice` alias H1. `free(p)` (L41) frees H1 only. When the frame is popped (L42), `p` dies, but `alice` in main still holds the old address of H1 and is now dangling.
- Leak mechanism: `free(p)` destroys H1, and H1 held the only pointer (`H1.name`) to H2. H2 is still allocated but unreachable.
- Bob: main frees `bob->name` (H4, L66) first and `bob` (H3, L67) second. The order matters: H3 holds the only pointer to H4, so freeing H3 first would lose H4 or force a read of `bob->name` from freed memory.

### Lifetimes

| Object | Memory | Starts | Ends |
|---|---|---|---|
| alice, bob (main) | stack | L44-47 | L71, return |
| name, age, i, len, p (person_new) | stack | L51 or L52, call | L33, return |
| p (person_free_partial) | stack | L69, call | L42, return |
| H1 | heap | L14, first call | L41 |
| H2 | heap | L21, first call | never freed: leaked until the process exits and the OS reclaims it |
| H3 | heap | L14, second call | L67 |
| H4 | heap | L21, second call | L66 |
| literals `Alice`, `Bob` | read-only data | program start | program end |

## 5. crash_example.c

### Stack frames and local variables

| Function | Frame holds | Created | Popped |
|---|---|---|---|
| main | nums = NULL, n = 0 | L24-25, entry | never returns: the process is terminated at L32 |
| allocate_numbers(0) | n = 0, arr = NULL, i = 0 | L30, call | L10, return NULL |

### Heap allocations

None. The `n <= 0` branch (L9-10) returns before any `malloc`, so no heap block is ever created.

### Pointers and aliases

- `arr` is NULL, `return NULL` copies that value out, and `nums` = NULL. A null pointer refers to no object, so `nums` is not an alias of anything.
- L32, `nums[0] = 42`, writes to address 0. No object lives there, so the access faults (segmentation fault) and the OS terminates the process. L34 (`printf`) and L36 (`free`) never run.
- The cause is that `main` never checks `nums` against NULL after the call.

### Lifetimes

| Object | Memory | Starts | Ends |
|---|---|---|---|
| nums, n (main) | stack | L24-25 | process terminated at L32 |
| n, arr, i (allocate_numbers) | stack | L30, call | L10, return |

## 6. Changes from the original version

This section lists everything the original version (key_execution_points_original.xlsx and its report) missed or had wrong, compared with this corrected version. aliasing_example.c and crash_example.c did not change.

### 6.1 stack_example.c

**Missing row, now added**

| Line | Event | Added |
|---|---|---|
| L32-33 | main entry | main frame created; main has no local variables; heap empty |

**Missing detail, now added**

| Line | Original | Corrected |
|---|---|---|
| L22, `dump_frame("enter", 0)` | New frame: local_int=100, local_buf[16], p_local | `label` = address of the literal `enter` (read-only data); `depth` = 0, copied from walk_stack's `depth`; `local_int` = 100 + depth = 100 (L5); `local_buf[16]` uninitialized at entry, then L9 sets `local_buf[0]` = `'A'` and L10 sets `local_buf[1]` = `'\0'`, so it holds `A` and the other 14 bytes stay uninitialized; `p_local` uninitialized until L7 |
| Note | dump_frame is called 8 times; calls at the same depth should reuse the same stack addresses | Adds: no heap is used, only stack variables, and the string literals live in read-only data; the rows show the depth 0 enter call and the depth 3 exit call, and every other call runs the same steps with only `label` and `depth` differing |

**Wording corrected**

| Line | Original | Corrected |
|---|---|---|
| L26 | Another frame pushed each time | Another frame added to the stack each time |
| L28 | Frame pushed and popped again | Frame added and popped again |
| L30 | walk_stack(3) returns, then depth 2, 1, 0 as it unwinds | the recursion is finishing and the stack is being emptied, one frame at a time, in the reverse order they were added. |

### 6.2 heap_example.c

**Missing rows, now added**

| Line | Event | Added |
|---|---|---|
| L44-47 | main entry | Frame: alice = NULL, bob = NULL; heap empty |
| L15 | `if (!p)` in person_new | False, since malloc succeeded; `return NULL` at L16 is skipped |
| L22 | `if (!p->name)` in person_new | False, since malloc succeeded; the cleanup path (`free(p)`, `return NULL` at L24-25) is skipped |
| L38 | `if (!p)` in person_free_partial | False, since p = H1 is not NULL; the early return at L39 is skipped |
| L42 | person_free_partial returns | Frame popped, so `p` is dead; `alice` still holds the old address of H1, which is now dangling |

**Heap labels renamed**

| Original | Corrected | Object |
|---|---|---|
| A1 | H1 | Alice's Person struct |
| A2 | H2 | Alice's name string |
| B1 | H3 | Bob's Person struct |
| B2 | H4 | Bob's name string |

**Missing detail, now added**

| Line | Original | Corrected |
|---|---|---|
| L51, Alice call | Frame: name, age, i, len, p | `name` = address of the literal `Alice` (read-only data, not stack or heap); `age` = 30; `i` = 0 (L12); `len` = 0 (L13); `p` uninitialized until malloc returns at L14 |
| L21 | Heap block A2 (6 bytes); p->name = A2 | Heap block H2 (6 bytes, uninitialized); `H1.name` = H2 (the struct now holds the address of H2) |
| L28-30 | A2 = `Alice\0` | H2 = `Alice\0` (6 bytes), so `H1.name` points at the string `Alice` |
| L32-33 | `p->age = 30, return p`: frame popped; alice = A1; A1 and A2 survive | `p->age = age, return p`: H1 = {name -> H2 (`Alice\0`), age = 30}, where `H1.age` = 30 is copied from the parameter `age`; frame popped, so the parameters and locals are dead; `alice` = H1; H1 and H2 survive |
| L52, Bob call | One short row: same pattern; B1 (struct) and B2 (4 bytes); bob = B1 | One row that summarizes the whole call: frame values (`name` = literal `Bob`, `age` = 41, `i` = 0, `len` = 0, `p` uninitialized until malloc); H3 allocated and `p` = H3; `len` = 3; H4 (4 bytes) allocated and `H3.name` = H4; H4 = `Bob\0`; `H3.age` = 41; frame popped; `bob` = H3; H3 = {name -> H4, age = 41}; H3 and H4 survive |
| L41, `free(p)` | A1 freed, but A2 is never freed | `p` = H1, so H1 (the struct) is freed; H2 is not freed, and the only pointer to it (`H1.name`) lived inside H1 |
| Note | person_free_partial frees only the struct; the name block is a second allocation that nothing frees, and its only pointer (alice->name) was inside A1 | person_free_partial(alice) frees only H1 at L41; H2 leaks (6 bytes) because its only pointer (`H1.name`) lived inside H1; Bob has no leak because main frees H4 (`bob->name`) at L66 before H3 (`bob`) at L67; after the call, `alice` in main still holds the old address of H1 and is dangling |

**Wording corrected**

| Line | Original | Corrected |
|---|---|---|
| L69 | Frame pushed; p = A1 | Frame added; p = H1 |

The rows for L66, L67 and L71 kept the same content and only changed labels (B2, B1 and A2 became H4, H3 and H2).

### 6.3 aliasing_example.c and crash_example.c

No rows were added, removed or changed.

### 6.4 Differences in the written report

- **stack_example:** the original report said the entry of `main` was not recorded. This report gives `main`'s frame its creation line (L32-33). It also adds the map of the deepest point with the `marker` values (0, 10, 20, 30), and the per-depth values of `local_int` (100 + d) and `local_buf` (the letters A to D).
- **heap_example:** this report adds the entry values of the `person_new` variables, the contents of each heap block including the pointer links (`H1.name` -> H2), the full Bob call, the dangling `alice` after L42, and why the order of Bob's two `free` calls matters. The original report had none of these.
- **Last section:** the original report ended with a list of what it did not record. This section replaces that list.
