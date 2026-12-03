# Valgrind Report

> Modified copy of `valgrind_report.md`, checked against `memory_maps.md`. Only the section "Analysis of each reported issue" was changed; the flags and the raw Valgrind reports are unchanged. Key: <mark><ins>underlined text</ins></mark> is added or changed text, and <mark><del>struck-through text</del></mark> is deleted text.

Valgrind flags: `--leak-check=full --show-leak-kinds=all --track-origins=yes`

## aliasing_example report

```
==9455== Memcheck, a memory error detector
==9455== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==9455== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==9455== Command: ./aliasing_example
==9455==
aliasing_example: aliasing and use-after-free (Valgrind should report it)
  a=0x4a91480 b=0x4a91480 a[2]=22 b[2]=22
  after free(a): b=0x4a91480 (dangling)
==9455== Invalid read of size 4
==9455==    at 0x40012F2: main (aliasing_example.c:42)
==9455==  Address 0x4a91488 is 8 bytes inside a block of size 20 free'd
==9455==    at 0x48538BF: free (vg_replace_malloc.c:990)
==9455==    by 0x40012CE: main (aliasing_example.c:38)
==9455==  Block was alloc'd at
==9455==    at 0x4850858: malloc (vg_replace_malloc.c:447)
==9455==    by 0x40011E4: make_numbers (aliasing_example.c:12)
==9455==    by 0x4001272: main (aliasing_example.c:30)
==9455==
  reading b[2]=22
==9455== Invalid write of size 4
==9455==    at 0x4001312: main (aliasing_example.c:44)
==9455==  Address 0x4a9148c is 12 bytes inside a block of size 20 free'd
==9455==    at 0x48538BF: free (vg_replace_malloc.c:990)
==9455==    by 0x40012CE: main (aliasing_example.c:38)
==9455==  Block was alloc'd at
==9455==    at 0x4850858: malloc (vg_replace_malloc.c:447)
==9455==    by 0x40011E4: make_numbers (aliasing_example.c:12)
==9455==    by 0x4001272: main (aliasing_example.c:30)
==9455==
==9455== Invalid read of size 4
==9455==    at 0x4001320: main (aliasing_example.c:45)
==9455==  Address 0x4a9148c is 12 bytes inside a block of size 20 free'd
==9455==    at 0x48538BF: free (vg_replace_malloc.c:990)
==9455==    by 0x40012CE: main (aliasing_example.c:38)
==9455==  Block was alloc'd at
==9455==    at 0x4850858: malloc (vg_replace_malloc.c:447)
==9455==    by 0x40011E4: make_numbers (aliasing_example.c:12)
==9455==    by 0x4001272: main (aliasing_example.c:30)
==9455==
  wrote b[3]=1234
==9455==
==9455== HEAP SUMMARY:
==9455==     in use at exit: 0 bytes in 0 blocks
==9455==   total heap usage: 2 allocs, 2 frees, 1,044 bytes allocated
==9455==
==9455== All heap blocks were freed -- no leaks are possible
==9455==
==9455== For lists of detected and suppressed errors, rerun with: -s
==9455== ERROR SUMMARY: 3 errors from 3 contexts (suppressed: 0 from 0)
```

## heap_example report

```
==9465== Memcheck, a memory error detector
==9465== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==9465== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==9465== Command: ./heap_example
==9465==
heap_example: allocations and a deliberate leak
  alice=0x4a91480 name=0x4a914d0 age=30
  bob=0x4a91520 name=0x4a91570 age=41
==9465==
==9465== HEAP SUMMARY:
==9465==     in use at exit: 6 bytes in 1 blocks
==9465==   total heap usage: 5 allocs, 4 frees, 1,066 bytes allocated
==9465==
==9465== 6 bytes in 1 blocks are definitely lost in loss record 1 of 1
==9465==    at 0x4850858: malloc (vg_replace_malloc.c:447)
==9465==    by 0x4001211: person_new (heap_example.c:21)
==9465==    by 0x40012FA: main (heap_example.c:51)
==9465==
==9465== LEAK SUMMARY:
==9465==    definitely lost: 6 bytes in 1 blocks
==9465==    indirectly lost: 0 bytes in 0 blocks
==9465==      possibly lost: 0 bytes in 0 blocks
==9465==    still reachable: 0 bytes in 0 blocks
==9465==         suppressed: 0 bytes in 0 blocks
==9465==
==9465== For lists of detected and suppressed errors, rerun with: -s
==9465== ERROR SUMMARY: 1 errors from 1 contexts (suppressed: 0 from 0)
```

## Analysis of each reported issue

Summary of everything Valgrind reported:

| # | Program | Valgrind message | Location | Error type | Memory object |
|---|---|---|---|---|---|
| 1 | aliasing_example | Invalid read of size 4 | L42 | use-after-free (read) | H1, heap block of 20 bytes |
| 2 | aliasing_example | Invalid write of size 4 | L44 | use-after-free (write) | H1, heap block of 20 bytes |
| 3 | aliasing_example | Invalid read of size 4 | L45 | use-after-free (read) | H1, heap block of 20 bytes |
| 4 | heap_example | 6 bytes in 1 blocks are definitely lost | allocated at L21 (call from L51) | memory leak, leak due to lost ownership | H2, the name string of `alice`, 6 bytes |

The object labels (H1, H2) are the ones used in the memory maps.

### aliasing_example

All three errors involve the same object. Valgrind's trace for each one says the block was allocated by `malloc` in `make_numbers` at L12 (called from `main` at L30) and freed by `free` in `main` at L38.

**Setup that causes all three errors.** `make_numbers` returns the address of H1 and `main` stores it in `a`. <mark><ins>At the return (L19) the frame of `make_numbers` is popped and `arr` dies, but H1 survives, so `a` becomes the only pointer to H1 and owns it.</ins></mark> Then `b = a` (L34) makes `b` an alias of the same block<mark><ins>, a non-owning one (no data is copied)</ins></mark>, so `a` and `b` both hold the address `0x4a91480`. `free(a)` (L38) ends the lifetime of H1. It receives a copy of the address, so it cannot reset `a` or `b`, and both pointers now dangle. Each error below is a dereference of `b` after that point.

**Issue 1: Invalid read of size 4 (L42, `b[2]`)**

- **Type of error:** invalid read, specifically a use-after-free read.
- **Memory object:** H1, a heap block of 20 bytes (5 ints). Valgrind reports the address `0x4a91488` as 8 bytes inside the freed block, which matches `b[2]`: 2 × 4 bytes = offset 8.
- **Lifetime violation:** the program reads 4 bytes from H1 after the lifetime of H1 ended at L38. `b` still holds the address, but the memory no longer belongs to the program. The program printed `22` here, which is the old value, but that is only because the allocator had not reused the bytes. Reading freed memory is undefined behavior, so the value is not guaranteed.

**Issue 2: Invalid write of size 4 (L44, `b[3] = 1234`)**

- **Type of error:** invalid write, specifically a use-after-free write.
- **Memory object:** H1. The address `0x4a9148c` is 12 bytes inside the freed block, which matches `b[3]`: 3 × 4 bytes = offset 12.
- **Lifetime violation:** the program stores 1234 into memory that was already returned to the allocator. This is more dangerous than the read, because the write can corrupt the allocator's own bookkeeping or the data of a later allocation that reuses these bytes.

**Issue 3: Invalid read of size 4 (L45, reading `b[3]`)**

- **Type of error:** invalid read, specifically a use-after-free read.
- **Memory object:** H1, at the same address `0x4a9148c` as issue 2.
- **Lifetime violation:** this reads back the value that issue 2 wrote into freed memory. The program printed `1234`, so the read appears to work, but it is the same dangling access through `b`. Valgrind lists it separately because it happens on a different line.

**What Valgrind did not report, and why.**

- L36 reads `a[2]` and `b[2]` before the `free`, while H1 is alive, so those accesses are valid.
- L40 prints the value of `b` but does not dereference it. No memory is accessed, so Valgrind has nothing to report, even though the pointer is already dangling.
- There is no leak. H1 was freed exactly once. <mark><ins>`b` must not be freed again, because that would be a second free of the same block.</ins></mark> The report shows 2 allocs and 2 frees, and 0 bytes in use at exit. The second allocation is not in the program's code. The total of 1,044 bytes is 20 bytes for H1 plus 1,024, which suggests it is the C library's buffer for `printf`.

### heap_example

**Issue 4: 6 bytes in 1 blocks are definitely lost (allocated at L21)**

- **Type of error:** memory leak, classified by Valgrind as definitely lost. The root cause is a leak due to lost ownership.
- **Memory object:** H2, the 6-byte name string `Alice\0`. Valgrind identifies a leaked block by where it was allocated: `malloc` called from `person_new` at L21, which was called from `main` at L51. L51 is the Alice call, so the leaked block belongs to `alice`. The Bob call is at L52 and does not appear.
- **Lifetime violation:** the lifetime of H2 never ends. It is allocated at L21 and nothing ever calls `free` on it. `person_free_partial(alice)` (L69) frees only the `Person` struct, H1, at L41. The name string is a second, separate allocation, and its only pointer was the field `H1.name`, stored inside H1. Once H1 was freed, that pointer no longer existed, so the program lost the only way to reach H2. The program was the only owner of that block and gave up ownership without freeing it. <mark><ins>The `if (!p)` check at L38 is false (`p` = H1), so the early return at L39 is skipped and `free(p)` at L41 runs on H1 only. At L42 the function returns and `p` dies. At the return of `main` (L71), H2 is still allocated with no pointer to it, and it stays allocated until the process exits and the OS reclaims it.</ins></mark>
- **Why "definitely lost":** at exit, Valgrind found no pointer anywhere in reachable memory to the start of the block. It is not "indirectly lost", because that category covers blocks that are reachable only through another leaked block. H1 was freed, not leaked, so H2 is not reached through anything. The other categories are 0: no possibly lost and no still reachable blocks.
- **The numbers agree with the code:** the program made 5 allocs, of which 4 were freed. The 4 allocations in the program's code are H1 (the Alice struct), H2, H3 (the Bob struct) and H4 (Bob's name). Together they are 16 + 6 + 16 + 4 = 42 bytes, and the remaining 1,024 of the 1,066 bytes is again most likely the buffer for `printf`. The frees are H1, H3 and H4 plus that buffer, which leaves 1 block in use at exit: H2, 6 bytes. Bob has no leak because `main` frees `bob->name` (H4) at L66 and then `bob` (H3) at L67. <mark><ins>The order matters: H3 holds the only pointer to H4, so freeing H3 first would lose H4 or force a read of `bob->name` from freed memory.</ins></mark>

- <mark><ins>**What Valgrind did not report:** after `person_free_partial` returns (L42), `alice` in `main` still holds the old address of H1 and is dangling. It is never dereferenced afterward, so Valgrind reports no invalid access for it.</ins></mark>

### Use of uninitialized memory

Neither program produced a use-of-uninitialised-value report, so `--track-origins=yes` had nothing to add. Both ERROR SUMMARY lines contain only the errors above: 3 errors for `aliasing_example` and 1 for `heap_example`, which is the leak.

### <mark><ins>Cross-check against memory_maps.md</ins></mark>

<mark><ins>Each Valgrind issue was compared with what memory_maps.md says. The heap labels H1 to H4 are the same in both files.</ins></mark>

| <mark><ins>Valgrind issue</ins></mark> | <mark><ins>Where in memory_maps.md</ins></mark> | <mark><ins>What memory_maps.md says</ins></mark> | <mark><ins>Result</ins></mark> |
|---|---|---|---|
| <mark><ins>Invalid read, aliasing_example L42</ins></mark> | <mark><ins>memory_maps.md, section 3, Pointers and aliases</ins></mark> | <mark><ins>L42 reads `b[2]`: an invalid read of 4 bytes at offset 8 of H1. The same section covers `b = a` (L34) and `free(a)` (L38), after which `a` and `b` both dangle.</ins></mark> | <mark><ins>Agrees</ins></mark> |
| <mark><ins>Invalid write, aliasing_example L44</ins></mark> | <mark><ins>memory_maps.md, section 3, Pointers and aliases</ins></mark> | <mark><ins>L44 writes `b[3] = 1234`: an invalid write of 4 bytes at offset 12.</ins></mark> | <mark><ins>Agrees</ins></mark> |
| <mark><ins>Invalid read, aliasing_example L45</ins></mark> | <mark><ins>memory_maps.md, section 3, Pointers and aliases</ins></mark> | <mark><ins>L45 reads `b[3]`: an invalid read at offset 12.</ins></mark> | <mark><ins>Agrees</ins></mark> |
| <mark><ins>No leak in aliasing_example</ins></mark> | <mark><ins>memory_maps.md, section 3, Pointers and aliases</ins></mark> | <mark><ins>No leak: H1 was freed exactly once.</ins></mark> | <mark><ins>Agrees with Valgrind's "All heap blocks were freed"</ins></mark> |
| <mark><ins>6 bytes definitely lost, heap_example</ins></mark> | <mark><ins>memory_maps.md, section 4, Heap allocations, Pointers and aliases, Lifetimes</ins></mark> | <mark><ins>H2 (6 bytes, allocated at L21) is never freed. `free(p)` at L41 frees H1, which held the only pointer to H2, so H2 stays allocated but unreachable.</ins></mark> | <mark><ins>Agrees</ins></mark> |
| <mark><ins>No leak for Bob, heap_example (1 block in use at exit)</ins></mark> | <mark><ins>memory_maps.md, section 4, Heap allocations and Pointers and aliases</ins></mark> | <mark><ins>H4 is freed at L66 and H3 at L67, in that order.</ins></mark> | <mark><ins>Agrees</ins></mark> |
| <mark><ins>L36 and L40 in aliasing_example (discussed above)</ins></mark> | <mark><ins>not covered in memory_maps.md</ins></mark> | <mark><ins>The section on `aliasing_example` lists only the accesses at L42, L44 and L45. L36 reads H1 while it is alive, and L40 only prints the value of `b`. Valgrind reports neither.</ins></mark> | <mark><ins>No conflict</ins></mark> |

## <mark><ins>Notes on changes from the original</ins></mark>

This section compares this file with the unmodified `valgrind_report.md`. Each change was checked against `memory_maps.md`. The highlighting in the sections above marks the same changes.

### Change list

| # | Type | Where | Original | Updated | Why |
|---|---|---|---|---|---|
| 1 | Added | Under the title | Nothing | A key explaining the highlighting | So a reader can tell added text from deleted text |
| 2 | Added | `aliasing_example`, "Setup that causes all three errors" | `make_numbers` returns H1 and `main` stores it in `a` | Adds that at L19 the `make_numbers` frame is popped and `arr` dies while H1 survives, so `a` becomes the only owner. Also calls `b` a non-owning alias, since no data is copied | Section 3 of memory_maps.md records the frame pop and the ownership hand-off. This makes the ownership chain complete before the free |
| 3 | Added | `aliasing_example`, "What Valgrind did not report", no-leak bullet | H1 was freed exactly once | Adds that `b` must not be freed again | memory_maps.md states this. A second free through `b` would be a different bug that Valgrind would report as an invalid free |
| 4 | Added | `heap_example`, "Lifetime violation" | Said `person_free_partial` frees only H1 and that the program lost the only pointer to H2 | Adds that the `if (!p)` check at L38 is false, so `free(p)` at L41 runs on H1 only. `p` dies at L42. At the return of `main` (L71), H2 is still allocated with no pointer to it, until the OS reclaims it at exit | Section 4 of memory_maps.md gives the L38, L41, L42 and L71 steps and says H2 is leaked until the process exits. They give the exact order of events that leaves H2 leaked |
| 5 | Added | `heap_example`, "The numbers agree with the code" | Bob has no leak because H4 is freed at L66 and H3 at L67 | Adds why the order matters: H3 holds the only pointer to H4, so freeing H3 first would lose H4 or read freed memory | Section 4 of memory_maps.md explains the order. It shows that Bob's two frees are correct because of the order, not by chance |
| 6 | Added | `heap_example`, new bullet "What Valgrind did not report" | Nothing | After L42, `alice` in `main` still holds the old address of H1 and dangles, but is never dereferenced | Section 4 of memory_maps.md says `alice` dangles after L42. Valgrind reports only accesses, so it stays silent. This matches the `aliasing_example` bullet on L40 |
| 7 | Added | New subsection "Cross-check against memory_maps.md" | Nothing | A 7-row table matching each Valgrind issue to what memory_maps.md says about it | Task 1 asks for verification against the memory maps. The table records that check and its result |
| 8 | Added | This notes section | Nothing | The change list and explanations | The request for a record of what changed |

### What each change means

- **Changes 2, 4 and 5** add detail without changing any conclusion. They spell out who owns each block, when each stack variable dies and why the order of the two frees matters, which is the ownership reasoning that the task asks for.
- **Change 3** closes a gap in the no-leak argument. No leak does not mean `b` is safe to free. `b` is a dangling alias, so freeing it would free H1 a second time.
- **Change 6** is a clarification. A dangling pointer that is never used is not a Valgrind error, so `alice` going stale after L42 is easy to miss. The bullet states it so it is not mistaken for a missed warning.
- **Change 7** found no disagreements. Every Valgrind issue lines up with what memory_maps.md says. The two lines it does not discuss (L36 and L40 of `aliasing_example`) change no memory state, and Valgrind reports nothing for them.

### What did not change

- The Valgrind flags and both raw Valgrind reports.
- The summary table of the four issues.
- The error type, memory object and lifetime violation given for issues 1 to 4, apart from the added sentences in changes 2 and 4.
- The "Use of uninitialized memory" section.
- The conclusion that `aliasing_example` has three use-after-free errors on H1 and `heap_example` has one leak of H2, caused by lost ownership.
