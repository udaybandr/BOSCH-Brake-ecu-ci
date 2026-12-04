/* Minimal unit-test harness: prints results and writes JUnit XML for Azure Pipelines. */
#include <stdio.h>
#include <string.h>
#include "brake.h"

#define MAX_TESTS 64
static struct { const char *name; int ok; } results[MAX_TESTS];
static int n_tests = 0, n_fail = 0;

#define CHECK(cond) do { \
    results[n_tests].name = #cond; results[n_tests].ok = (cond) ? 1 : 0; \
    if (!results[n_tests].ok) { n_fail++; } \
    printf("%s: %s\n", results[n_tests].ok ? "PASS" : "FAIL", #cond); \
    n_tests++; } while (0)

static void write_junit(const char *path, const char *suite)
{
    FILE *f = fopen(path, "w");
    int i;
    if (f == NULL) { return; }
    fprintf(f, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(f, "<testsuite name=\"%s\" tests=\"%d\" failures=\"%d\">\n", suite, n_tests, n_fail);
    for (i = 0; i < n_tests; i++)
    {
        char name[256];
        size_t j, k = 0;
        for (j = 0; results[i].name[j] != '\0' && k < sizeof(name) - 6; j++)
        {   /* escape XML special characters */
            char c = results[i].name[j];
            if (c == '<') { memcpy(&name[k], "&lt;", 4); k += 4; }
            else if (c == '>') { memcpy(&name[k], "&gt;", 4); k += 4; }
            else if (c == '&') { memcpy(&name[k], "&amp;", 5); k += 5; }
            else if (c == '"') { memcpy(&name[k], "&quot;", 6); k += 6; }
            else { name[k++] = c; }
        }
        name[k] = '\0';
        fprintf(f, "  <testcase classname=\"%s\" name=\"%s\">%s</testcase>\n", suite, name,
                results[i].ok ? "" : "<failure message=\"assertion failed\"/>");
    }
    fprintf(f, "</testsuite>\n");
    fclose(f);
}

int main(int argc, char **argv)
{
    const char *out = (argc > 1) ? argv[1] : "test-results.xml";

    /* sensor */
    CHECK(sensor_is_valid(0U) == true);
    CHECK(sensor_is_valid(SENSOR_MAX) == true);
    CHECK(sensor_is_valid(SENSOR_MAX + 1U) == false);
    /* slip */
    CHECK(slip_percent(1000U, 1000U) == 0U);
    CHECK(slip_percent(1000U, 750U) == 25U);
    CHECK(slip_percent(10U, 0U) == 0U);
    /* ABS decisions */
    CHECK(abs_decide(1000U, 980U) == ABS_APPLY);
    CHECK(abs_decide(1000U, 850U) == ABS_HOLD);
    CHECK(abs_decide(1000U, 600U) == ABS_RELEASE);
    CHECK(abs_decide(5000U, 600U) == ABS_APPLY);   /* invalid sensor -> fallback */
#ifdef VARIANT_PREMIUM
    /* ESP */
    CHECK(esp_intervene(120, 40) == true);
    CHECK(esp_intervene(40, 20) == false);
    CHECK(esp_intervene(-100, 0) == true);
#endif

    write_junit(out, variant_name());
    printf("%s: %d tests, %d failed\n", n_fail ? "TESTS FAILED" : "ALL TESTS PASSED", n_tests, n_fail);
    return n_fail ? 1 : 0;
}
