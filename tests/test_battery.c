/*
 * Hardware-independent battery conversion regression tests.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../battery.h"

#define TOLERANCE 0.000000001

static unsigned int passed = 0;
static unsigned int failed = 0;

static void check(const char *name, uint16_t raw,
                  double actual, double expected)
{
    if (isfinite(actual) &&
        fabs(actual - expected) <= TOLERANCE) {
        printf("PASS: %-24s 0x%04X = %.8f\n",
               name, (unsigned int)raw, actual);
        passed++;
    } else {
        fprintf(stderr,
                "FAIL: %s 0x%04X: expected %.8f, got %.8f\n",
                name, (unsigned int)raw, expected, actual);
        failed++;
    }
}

int main(void)
{
    printf("=== Voltage conversion tests ===\n");

    check("Zero voltage",
          0x0000, battery_voltage(0x0000), 0.0);

    check("Minimum increment",
          0x0010, battery_voltage(0x0010), 0.00125);

    check("Observed 3.9275 V",
          0xC460, battery_voltage(0xC460), 3.9275);

    check("Observed 3.9975 V",
          0xC7E0, battery_voltage(0xC7E0), 3.9975);

    check("Observed 4.0000 V",
          0xC800, battery_voltage(0xC800), 4.0);

    check("Observed 4.21875 V",
          0xD2F0, battery_voltage(0xD2F0), 4.21875);

    check("Unused low bits",
          0xC80F, battery_voltage(0xC80F), 4.0);

    check("Maximum register value",
          0xFFFF, battery_voltage(0xFFFF), 5.11875);

    printf("\n=== State-of-charge conversion tests ===\n");

    check("Zero charge",
          0x0000, battery_soc(0x0000), 0.0);

    check("Minimum SOC increment",
          0x0001, battery_soc(0x0001), 0.00390625);

    check("Half charge",
          0x3200, battery_soc(0x3200), 50.0);

    check("Observed 73.07 percent",
          0x4912, battery_soc(0x4912), 73.0703125);

    check("Observed 76.51 percent",
          0x4C82, battery_soc(0x4C82), 76.5078125);

    check("Full charge",
          0x6400, battery_soc(0x6400), 100.0);

    check("Above nominal full charge",
          0x6500, battery_soc(0x6500), 101.0);

    printf("\n=== Regression test summary ===\n");
    printf("Passed: %u\n", passed);
    printf("Failed: %u\n", failed);
    printf("Total:  %u\n", passed + failed);

    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
