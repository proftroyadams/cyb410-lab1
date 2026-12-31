# CYB 410 Lab 1: the check that never ran

50 points. Individual work. Due Monday, January 25, 2027, 11:59 PM Arizona time.
Plan on about six hours, including reading.

## Background
In 2014 a duplicated `goto` in Apple's TLS code skipped a signature check
(CVE-2014-1266). `release.c` is a small program written for this lab that has a
bug of the same family. Work only on this code.

## Setup
Create your own copy from the template repository. Set Visibility to Private,
because GitHub starts with Public. Open your copy in Codespaces. The first start
takes a few minutes. If asked whether you trust the folder, choose Trust Folder &
Continue. Then run:

    make test

Both supplied tests pass. The program is still unsafe.

## Part 1: reproduce (10 points)
Write a test showing that `verify_release` accepts something it must reject.
Run it and copy the failing output into `WRITEUP.md`.

## Part 2: test the contract (15 points)
Read `release.h`. Add one test for every rule it states, including the boundary
values. Each test must be able to fail on its own.

## Part 3: find and fix (10 points)
Fix `release.c`. Keep the change as small as you can, then make the code harder
to break the same way again (for example braces, or one exit path per check).
`make test` must pass.

## Part 4: ask the tools (5 points)
Restore the original bug in a scratch copy and try each command. Record which
ones report it, with the message. Your own tests should fail here, and that is
expected. In the coverage report, look for the lines that never ran.

    gcc -Wall -Wextra -c release.c
    clang -Wall -Wextra -Wunreachable-code -c release.c
    gcc --coverage -o cov release.c test_release.c && ./cov ; gcovr -r .

## Part 5: explain (10 points)
In `WRITEUP.md`, in your own words (about 250 words):
1. Why did the two supplied tests pass?
2. Why can a reviewer miss this line?
3. Which one practice would you require on a team, and what would it not catch?

## Submit in Canvas
A zip of `release.c`, `test_release.c` and `WRITEUP.md`. The zip is what gets
graded; a link to your repository is optional. If you used generative AI, name
the tool and say how you used it.
