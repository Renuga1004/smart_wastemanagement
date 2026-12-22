/*
 * Smart Waste Management System (simulation)
 * Build: gcc -std=c99 -Wall -Wextra smart_waste.c -o smart_waste
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BINS        50
#define ALERT_LEVEL     80      /* percent full */
#define TRUCK_CAPACITY  500.0f  /* litres */

typedef struct {
    int   id;
    char  location[40];
    float capacity;   /* litres */
    int   fill;       /* percent, 0-100 */
    int   collections;
} Bin;

static Bin bins[MAX_BINS];
static int binCount = 0;

/* Returns 1 on success, 0 on bad input; exits on end of input. */
static int readInt(const char *prompt, int *out)
{
    char line[64];
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin))
        exit(0);
    return sscanf(line, "%d", out) == 1;
}

static void addBin(const char *location, float capacity, int fill)
{
    if (binCount >= MAX_BINS) {
        printf("Bin limit reached.\n");
        return;
    }
    Bin *b = &bins[binCount];
    b->id = binCount + 1;
    snprintf(b->location, sizeof b->location, "%s", location);
    b->capacity = capacity;
    b->fill = fill;
    b->collections = 0;
    binCount++;
}

static void registerBin(void)
{
    char name[40];
    int cap, c;

    printf("Location: ");
    if (scanf(" %39[^\n]", name) != 1)
        exit(0);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    if (!readInt("Capacity (litres): ", &cap) || cap <= 0 ||
        cap > TRUCK_CAPACITY) {
        printf("Capacity must be 1-%.0f.\n", TRUCK_CAPACITY);
        return;
    }
    addBin(name, (float)cap, 0);
}

static void showBins(void)
{
    printf("\n%-4s %-18s %-8s %-6s %s\n",
           "ID", "Location", "Litres", "Fill", "Status");
    for (int i = 0; i < binCount; i++) {
        const Bin *b = &bins[i];
        const char *status = b->fill >= ALERT_LEVEL ? "FULL - ALERT"
                           : b->fill >= 50          ? "Half"
                                                    : "OK";
        printf("%-4d %-18s %-8.0f %3d%%   %s\n",
               b->id, b->location, b->capacity, b->fill, status);
    }
}

/* Stands in for ultrasonic sensor readings. */
static void simulateSensors(void)
{
    for (int i = 0; i < binCount; i++) {
        bins[i].fill += rand() % 31;
        if (bins[i].fill > 100)
            bins[i].fill = 100;
    }
    printf("Sensor readings updated.\n");
    showBins();
}

static int byFillDesc(const void *a, const void *b)
{
    const Bin *x = *(const Bin *const *)a;
    const Bin *y = *(const Bin *const *)b;
    return y->fill - x->fill;
}

/* Collects alerted bins, fullest first, unloading when the truck is full. */
static void collectWaste(void)
{
    Bin *queue[MAX_BINS];
    int n = 0, trips = 1;
    float load = 0, total = 0;

    for (int i = 0; i < binCount; i++)
        if (bins[i].fill >= ALERT_LEVEL)
            queue[n++] = &bins[i];

    if (n == 0) {
        printf("No bins need collection.\n");
        return;
    }
    qsort(queue, n, sizeof queue[0], byFillDesc);

    printf("\nCollection order:\n");
    for (int i = 0; i < n; i++) {
        float waste = queue[i]->capacity * queue[i]->fill / 100.0f;
        if (load + waste > TRUCK_CAPACITY) {
            printf("  -- truck full, unload at depot --\n");
            load = 0;
            trips++;
        }
        printf("  Bin %d (%s): %.0f L\n",
               queue[i]->id, queue[i]->location, waste);
        load += waste;
        total += waste;
        queue[i]->fill = 0;
        queue[i]->collections++;
    }
    printf("Collected %.0f L in %d trip(s).\n", total, trips);
}

static void report(void)
{
    printf("\nCollections per bin:\n");
    for (int i = 0; i < binCount; i++)
        printf("  %-18s %d\n", bins[i].location, bins[i].collections);
}

int main(void)
{
    int choice;
    srand((unsigned)time(NULL));

    addBin("Market Road", 240, 60);
    addBin("City Park", 120, 30);
    addBin("Bus Station", 240, 85);
    addBin("School Gate", 120, 45);

    for (;;) {
        printf("\n1.View bins  2.Read sensors  3.Collect\n"
               "4.Add bin    5.Report        0.Exit\n");
        if (!readInt("Choice: ", &choice)) {
            printf("Enter a number.\n");
            continue;
        }
        switch (choice) {
        case 1: showBins();        break;
        case 2: simulateSensors(); break;
        case 3: collectWaste();    break;
        case 4: registerBin();     break;
        case 5: report();          break;
        case 0: return 0;
        default: printf("Invalid choice.\n");
        }
    }
}
