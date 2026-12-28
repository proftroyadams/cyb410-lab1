#include <stdio.h>
#include "release.h"

#define KEY 0x410u

static int failures;

static void expect(const char *label, int got, int want)
{
    printf("%-4s %s\n", got == want ? "ok" : "FAIL", label);
    if (got != want)
        failures++;
}

int main(void)
{
    static const uint8_t body[] = "print('hello')";
    release_t good = { "editor", 7, body, sizeof body, 0 };
    good.signature = sign_release(&good, KEY);

    expect("a correctly signed, newer release is accepted",
           verify_release(&good, 6, KEY), 0);
    expect("an older release is rejected",
           verify_release(&good, 9, KEY), -1);

    /* TODO (Part 2): add tests for the cases this file does not cover. */

    printf("%d failure(s)\n", failures);
    return failures != 0;
}
