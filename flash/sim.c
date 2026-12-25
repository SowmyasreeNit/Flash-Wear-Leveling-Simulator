// One logical write replaces an entire block. Erase the old copy immediately.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
enum { LOGICAL = 16, PHYSICAL = 20, WRITES = 10000 };
typedef struct {
    unsigned map[LOGICAL], data[PHYSICAL], erases[PHYSICAL];
    bool used[PHYSICAL];
} Flash;

static void write_block(Flash *f, unsigned address, unsigned value) {
    unsigned next = PHYSICAL;
    for (unsigned i = 0; i < PHYSICAL; ++i) {
        if (!f->used[i] && (next == PHYSICAL || f->erases[i] < f->erases[next]))
            next = i;
    }
    assert(next < PHYSICAL);
    unsigned old = f->map[address];
    f->data[next] = value;
    f->used[next] = true;
    f->map[address] = next;
    f->used[old] = false;
    f->data[old] = 0;
    ++f->erases[old];
}

static unsigned report(const char *label, const unsigned *counts) {
    unsigned peak = 0, total = 0;
    printf("%-10s", label);
    for (unsigned i = 0; i < PHYSICAL; ++i) {
        printf(" %u", counts[i]);
        total += counts[i];
        if (counts[i] > peak) peak = counts[i];
    }
    printf(" | peak %u, total %u\n", peak, total);
    assert(total == WRITES);
    return peak;
}

int main(int argc, char **argv) {
    const char *mode = argc == 2 ? argv[1] : "";
    bool hot = !strcmp(mode, "hot"), mixed = !strcmp(mode, "mixed");
    if (argc != 2 || (!hot && !mixed && strcmp(mode, "uniform"))) {
        fprintf(stderr, "Usage: %s hot|mixed|uniform\n", argv[0]);
        return EXIT_FAILURE;
    }
    Flash f = {0};
    unsigned expected[LOGICAL] = {0}, fixed[PHYSICAL] = {0};
    for (unsigned i = 0; i < LOGICAL; ++i) {
        f.map[i] = i;
        f.used[i] = true;
    }
    for (unsigned n = 0; n < WRITES; ++n) {
        unsigned addr = n % LOGICAL;
        if (hot) addr = 0;
        if (mixed) addr = n % 5 ? 0 : 1 + (n / 5) % (LOGICAL - 1);
        ++fixed[addr];
        expected[addr] = n + 1;
        write_block(&f, addr, n + 1);
        bool seen[PHYSICAL] = {0};
        for (unsigned i = 0; i < LOGICAL; ++i) {
            unsigned p = f.map[i];
            assert(p < PHYSICAL && !seen[p] && f.data[p] == expected[i]);
            seen[p] = true;
        }
        for (unsigned i = 0; i < PHYSICAL; ++i) assert(seen[i] == f.used[i]);
    }
    puts(mode);
    unsigned baseline = report("fixed", fixed);
    unsigned peak = report("dynamic", f.erases);
    if (hot) assert(baseline == WRITES && peak == WRITES / 5);
    if (mixed) assert(baseline == 8000 && peak < baseline);
    if (!hot && !mixed) assert(baseline == 625 && peak == 500);
    return 0;
}
