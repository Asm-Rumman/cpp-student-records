#pragma once
#include <cmath>
#include <iostream>
#include <string>

// Tiny test helper: counts passes and failures, prints failing lines.
static int g_passed = 0, g_failed = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (cond) { ++g_passed; }                                            \
        else { ++g_failed; std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
                                     << "  " #cond "\n"; }                   \
    } while (0)

#define CHECK_NEAR(a, b) CHECK(std::fabs((a) - (b)) < 1e-9)

#define CHECK_THROWS(expr, ExType)                                           \
    do {                                                                     \
        bool caught = false;                                                 \
        try { expr; } catch (const ExType&) { caught = true; } catch (...) {} \
        CHECK(caught);                                                       \
    } while (0)
