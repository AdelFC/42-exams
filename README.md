# 42-exams

School 42 · C and C++ · 2025–2026

My solutions to the exam exercises of the 42 common core, written while training for ranks 03 to 06.

## What it does

| Exam | Exercises |
|---|---|
| [exam03](exam03) | `filter`, `gnl`, `n_queen`, `permutations`, `power_set`, `rip`, `life` |
| [exam04](exam04) | `microshell`, a minimal shell with pipes and `cd` |
| [exam05](exam05) | `bigint`, `vect2` and `polyset`, three C++ class exercises |
| [exam06](exam06) | `mini_serv`, a chat server built on `select` |

Only my own code is here. The exam subjects and the files they provide are not included, so the C++ exercises of exam05 need the subject's `main.cpp` and base classes to build.

## Run it

Requires `cc`. Each C exercise is a single file:

    cc -Wall -Wextra -Werror exam03/n_queen.c -o n_queen
    ./n_queen 4
