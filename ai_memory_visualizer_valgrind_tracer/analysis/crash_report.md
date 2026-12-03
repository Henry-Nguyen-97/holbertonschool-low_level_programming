# Crash Report: crash_example.c

## 1. Description of the crash

`crash_example` was built with the provided Makefile (`-Wall -Wextra -Werror -pedantic -std=gnu89 -g`) and run normally. Its output was:

```
crash_example: deterministic NULL dereference (segmentation fault)
  requesting n=0
Segmentation fault         ./crash_example
```

The program prints the banner (L27) and `requesting n=0` (L28), then the operating system terminates it. The line `nums[0]=...` (L34) never appears, so the failure happens at or before L32, and the code shows that L32 is the first access that can fail. Nothing was modified to produce this result.

The crash happens at one statement:

```c
nums[0] = 42;      /* L32, in main */
```

This is a 4-byte write through `nums`, a pointer whose value is NULL, so it targets address 0.

## 2. Root cause

**`main` uses the pointer returned by `allocate_numbers` without checking whether it is NULL.**

`allocate_numbers(0)` returns NULL by design. Its first check, `if (n <= 0) return NULL;` (L9-10), fires because `main` passes `n = 0`. `main` stores the result in `nums` (L30) and then writes through it (L32) with no test in between.

Two facts combine to cause the crash:

- **Trigger:** `n` is 0, so the function takes its early NULL return. Returning NULL for `n <= 0` is a defined behaviour of the function, not a bug.
- **Defect:** the caller does not handle the NULL return. This is the root cause. Without it, the NULL return would be harmless.

## 3. Causal chain, from code to the invalid access

| Step | Line | What happens | Memory state |
|---|---|---|---|
| 1 | L24-25 | `nums = NULL`, `n = 0` | `main` frame (stack): `nums = NULL`, `n = 0` |
| 2 | L27-28 | The banner and `requesting n=0` are printed | No change |
| 3 | L30 | `allocate_numbers(0)` is called | New frame (stack): `n = 0`, `arr = NULL`, `i = 0` |
| 4 | L9-10 | `n <= 0` is true, so `return NULL` runs | `malloc` at L12 is never reached, so no heap block is created |
| 5 | L30 | The call returns and its frame is popped | `nums` receives the value NULL; `arr`, `n`, `i` of the callee are dead |
| 6 | L32 | `nums[0] = 42` is evaluated as `*(nums + 0) = 42` | A 4-byte store to address 0 |
| 7 | L32 | The CPU raises a fault for address 0, and the kernel terminates the process | L34 (`printf`) and L36 (`free`) never run |

### Stack, heap or both

| Memory | Involved? | Detail |
|---|---|---|
| Stack | Only as the holder of the pointer | `nums` lives in `main`'s frame and is a valid variable. Its value is NULL, so the write does not touch the stack |
| Heap | No | `malloc` was never called, so no heap block exists |
| Address 0 | Yes, this is the target | It is not part of any stack or heap object |

The access is therefore neither a stack access nor a heap access. A valid stack variable holds a pointer that refers to no object at all.

## 4. Why the memory access is invalid

**Category of undefined behavior: null pointer dereference.**

In C, a null pointer is guaranteed to compare unequal to a pointer to any object, so it points to no object. Applying `*` to it, which is what `nums[0]` means, is undefined behavior. The C standard places no requirements on what happens next.

This case is not another category of memory error:

- **Not use-after-free:** nothing was ever allocated, so nothing was freed.
- **Not an out-of-bounds access:** there is no array whose bounds could be exceeded.
- **Not use of an uninitialized pointer:** `nums` is explicitly initialized to NULL at L24, and it holds exactly that value at L32.

The segmentation fault is the usual result of this undefined behavior, but it is not guaranteed by the language. On typical operating systems, address 0 is deliberately left unmapped. A store to it causes a page fault, and the kernel answers by sending the process a SIGSEGV signal, which ends it. On other platforms, address 0 can be valid memory, and the write would not fault. The fault is only the visible effect. The bug is the dereference at L32.

### Why the crash is deterministic

Every step above depends only on constants in the code: `n` is fixed at 0, and `allocate_numbers` returns NULL for that value on every run. The path never reaches `malloc`, so allocator state, heap layout and address randomization play no part. The same statement faults on every run. The explanation can be derived from reading the code and does not need another run.

### What would not have been a problem

`free(nums)` at L36 would be harmless on its own, because `free(NULL)` is defined to do nothing. The line is simply never reached.

## 5. Evaluation of AI-proposed causes and fixes

An AI tool was asked for possible causes and fixes. Each suggestion was checked against the code. The AI's explanations are treated as hypotheses.

### Causes

| AI suggestion | Verdict | Reason |
|---|---|---|
| `n` is 0, so the function returns NULL at L10 | Correct, but only the trigger | Confirmed by the `requesting n=0` output and by L9-10. Returning NULL for `n <= 0` is intended behaviour |
| `main` does not check for NULL before L32 | Correct, and the root cause | Nothing between L30 and L32 tests `nums`. One detail was wrong: the AI called the NULL return "documented behaviour", but the code has no documentation or comment saying so. The only evidence is L9-10 |
| `malloc` could fail and return NULL (L13-14) | True about the code, but not a cause here | L10 returns first, so `malloc` is never called. It is a related risk, not an explanation of this crash |
| The return value is ambiguous, because NULL means both "bad argument" and "out of memory" | A design observation, not a cause | Even with separate error codes, the crash would still happen if `main` skipped the check |

### Fixes

| AI suggestion | Verdict | Reason |
|---|---|---|
| Check the result in `main` before L32 | Correct | Removes the invalid access at its source |
| Pass a positive `n` | Incorrect as a fix | Works only for this input and leaves the missing check in place. It would also defeat the purpose of the program, which exists to demonstrate this crash |
| Validate `n` in `main` before the call | Partial | The function already validates `n`, so this is redundant. It also leaves `malloc` failure and the unchecked `nums` unguarded |
| Return a status code and pass the pointer through an output parameter | Reasonable but beyond what the crash needs | Does not fix anything unless the caller checks the status, so it depends on the first fix |

## 6. Suggested fix (optional, not applied)

*This section is a suggestion only. The code was not modified in this analysis.*

Test the result of `allocate_numbers` before using it, and stop on failure:

```c
nums = allocate_numbers(n);
if (nums == NULL)
{
    printf("  allocation failed or n is not positive\n");
    return (1);
}

nums[0] = 42;
```

With this check, `main` returns before L32 when `nums` is NULL, so the dereference never happens. It also covers the `malloc` failure path at L13-14 with the same test.
