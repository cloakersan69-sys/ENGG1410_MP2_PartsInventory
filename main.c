#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventory.h"

/* William Bailey 1387068 */
/* Eric Viloria De Brito 1414308 */

int main(int argc, char *argv[])
{
    int status = 0;
    Inventory inv;
    const char *filename = NULL;
    const char *cmd = "list";   /* default when no command is given */
    int qty = 0;                /* used by restock */
    int limit = 0;              /* used by lowstock */
    char *end;
    long v;

    /* ---- STEP 1: validate the command line BEFORE loading ---- */
    if (argc < 2) {
        fprintf(stderr, "usage: %s FILE [COMMAND [ARGS]]\n", argv[0]);
        return 1;
    }

    filename = argv[1];
    if (argc >= 3) {
        cmd = argv[2];
    }

    /* unknown command */
    if (strcmp(cmd, "list") != 0 && strcmp(cmd, "find") != 0 &&
        strcmp(cmd, "lowstock") != 0 && strcmp(cmd, "value") != 0 &&
        strcmp(cmd, "restock") != 0) {
        fprintf(stderr, "error: unknown command '%s'\n", cmd);
        return 1;
    }

    /* wrong number of arguments: "is this command" AND "wrong count" */
    if ((strcmp(cmd, "list") == 0 && argc != 2 && argc != 3) ||
        (strcmp(cmd, "value") == 0 && argc != 3) ||
        ((strcmp(cmd, "find") == 0 || strcmp(cmd, "lowstock") == 0) && argc != 4) ||
        (strcmp(cmd, "restock") == 0 && argc != 5)) {
        fprintf(stderr, "error: wrong number of arguments\n");
        return 1;
    }

    /* numeric arguments */
    if (strcmp(cmd, "restock") == 0) {
        v = strtol(argv[4], &end, 10);
        if (end == argv[4] || *end != '\0') {
            fprintf(stderr, "error: '%s' is not a valid quantity\n", argv[4]);
            return 1;
        }
        qty = (int)v;
    }
    else if (strcmp(cmd, "lowstock") == 0) {
        v = strtol(argv[3], &end, 10);
        if (end == argv[3] || *end != '\0' || v < 0) {
            fprintf(stderr, "error: '%s' is not a valid limit\n", argv[3]);
            return 1;
        }
        limit = (int)v;
    }

    /* ---- STEP 2: load ---- */
    int result = load_inventory(filename, &inv);

    if (result == 0) {
        fprintf(stderr, "error: cannot open %s\n", filename);
        return 1;
    }
    if (result == -1) {
        fprintf(stderr, "error: out of memory\n");
        return 1;
    }

    /* ---- STEP 3: run the commands ---- */
    if (strcmp(cmd, "list") == 0)
    {
        if (inv.count == 0) {
            printf("no parts found\n");
        }
        else {
            print_inventory(&inv);
        }
    }
    else if (strcmp(cmd, "find") == 0)
    {
        Part *p = find_part(&inv, argv[3]);
        if (p == NULL) {
            printf("No part %s.\n", argv[3]);
        }
        else {
            print_part(p);
        }
    }
    else if (strcmp(cmd, "lowstock") == 0)
    {
        int n = print_low_stock(&inv, limit);
        if (n == 0) {
            printf("no parts below limit\n");
        }
    }
    else if (strcmp(cmd, "value") == 0)
    {
        printf("%d parts, total value $%.2f\n", inv.count, inventory_value(&inv));
    }
    else if (strcmp(cmd, "restock") == 0)
    {
        Part *p = find_part(&inv, argv[3]);

        if (p == NULL) {
            fprintf(stderr, "error: no part %s\n", argv[3]);
            status = 1;
        }
        else {
            int oldQty = p->qty; // save old qty to display at the end, as the p->qty sets a new value
            if (restock_part(p, qty) == 0)
            {
                fprintf(stderr, "error: restock amount must be positive\n");
                status = 1;
            }
            else if (save_inventory(filename, &inv) == 0)
            {
                fprintf(stderr, "error: could not save %s\n", filename);
                status = 1;
            }
            else
            {
                printf("Restocked %s: %d -> %d. Saved %s.\n", p->part_no, oldQty, p->qty, filename);
            }
        }
    }

    /* ---- STEP 4: always free, one return at the bottom ---- */
    free_inventory(&inv);
    return status;
}