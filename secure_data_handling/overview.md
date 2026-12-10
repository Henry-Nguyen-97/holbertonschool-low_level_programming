# Secure Data Handling Lab: Task 0 Codebase Familiarization

`secure_store` is an in-memory session store. It keeps sessions in a singly linked list and is driven by text commands read from stdin: `ADD`, `GET`, `SET`, `DEL`, `CLEAR`, `EXIT`.

---

## 1. What each file is responsible for

| File | Role | Responsible for |
|---|---|---|
| `main.c` | CLI (user interface) | Reads one command per line, splits it with `strtok`, calls the matching store/session function, and prints `OK` / `NO` / `FOUND` / `NOTFOUND`. Creates the `store_t` as a local (stack) variable and calls `store_destroy` on exit. |
| `session.h` | Data structure definition | Defines `session_t` (`id`, `uid`, `data`, `data_len`) and declares `session_create`, `session_set_data` and `session_destroy`. |
| `session.c` | Business logic (sessions) | Creates a session, replaces its data buffer, and destroys it. |
| `store.h` | Data structure definition | Defines `node_t` (a list link: `sess` + `next`) and `store_t` (`head`), and declares `store_init`, `store_add`, `store_get`, `store_delete` and `store_destroy`. |
| `store.c` | Business logic (linked list) | Initializes the list, adds a session at the head (rejecting duplicate IDs), finds a session by ID, deletes one session, and destroys the whole list. `node_create` is a private helper. |
| `Makefile` | Build | Compiles `main.c`, `store.c` and `session.c` with `-std=gnu89 -Wall -Wextra -Werror -pedantic -g` and links them into one binary, `secure_store`. Has `all`, `clean` and `re` targets. |

### How a command flows through the files

| Command | `main.c` calls | Then |
|---|---|---|
| `ADD <id> <uid> <data>` | `session_create` | `store_add` |
| `GET <id>` | `store_get` | prints the session's id, uid and data length |
| `SET <id> <data>` | `store_get` | `session_set_data` |
| `DEL <id>` | `store_delete` | `session_destroy` (called from inside `store_delete`) |
| `CLEAR` | `store_destroy` | `store_init` |
| `EXIT` / end of input | `store_destroy` | program ends |
| anything else (commands are case-sensitive) | nothing | prints `NO` |
| blank or space-only line | nothing | skipped, no output |

---

## 2. Where sessions are allocated and freed

### Allocated

| Where | Call | What |
|---|---|---|
| `session.c`, `session_create` | `malloc` | the `session_t` struct |
| `session.c`, `session_create` | `malloc` | the `data` buffer (only when `data_len > 0`); data is copied in with `memcpy` |
| `session.c`, `session_set_data` | `realloc` | a resized `data` buffer for the new data |
| `store.c`, `node_create` (called by `store_add`) | `malloc` | the `node_t` that links the session into the list |

`session_create` does **not** allocate the `id`. It stores the pointer it receives, and in `main.c` that pointer points into the local `line[512]` input buffer.

### Freed

| Where | What it frees |
|---|---|
| `session.c`, `session_destroy` | `s->id`, then `s->data`, then the `session_t` struct |
| `session.c`, `session_set_data` | the `data` buffer, when the new length is 0 (not reachable from the CLI: `SET` with no data prints `NO` before calling it) |
| `store.c`, `store_delete` | calls `session_destroy` on the matching session, then frees its node |
| `store.c`, `store_destroy` | for every node: calls `session_destroy`, then frees the node; resets `head` to `NULL` |

`store_destroy` is reached from two places in `main.c`: the `CLEAR` command, and program exit.

### Ownership expectations stated in `main.c`

- `id` and `data` come from the input buffer, and their "lifetime ends after loop iteration".
- "Deletion in the CLI is delete-and-destroy: the store must free the session." (`DEL` passes `out` as `NULL`.)

### Observed when run

- `ADD`, `GET` and `SET` run without crashing (e.g. `FOUND a1 5 5`, then `FOUND a1 5 3` after `SET a1 bye`).
- The program crashes as soon as it frees a stored session: `DEL` on an existing id, `CLEAR`, or `EXIT` / end of input while the store holds at least one session. The way it crashes changes from run to run, even with the same input: `free(): invalid pointer`, `munmap_chunk(): invalid pointer` (both "Aborted"), or a segmentation fault.
- With an empty store, or `DEL` on an id that doesn't exist, nothing is freed and there is no crash (`DEL zz` prints `NO`).
- An unknown command, including a lowercase one such as `add`, prints `NO`. Blank or space-only lines are skipped with no output.

---

## 3. Which files I am allowed to modify later

| File | Modify? |
|---|---|
| `session.c` | **Yes** |
| `store.c` | **Yes** |
| `main.c` | No: the checker restores the original |
| `session.h` | No |
| `store.h` | No |
| `Makefile` | No |

Constraints:

- No changes to the public API (function names and signatures).
- CLI behaviour and output must stay exactly the same.
- Must compile with `gcc -std=gnu89 -Wall -Wextra -Werror -pedantic`.
