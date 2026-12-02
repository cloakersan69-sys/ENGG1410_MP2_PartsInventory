#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventory.h"

// William Bailey 1387068
// Eric Viloria De Brito 1414308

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
    /* too few arguments: must come before any use of argv[1] */
    if (argc < 2) {
        fprintf(stderr, "usage: %s FILE [COMMAND [ARGS]]\n", argv[0]);
        return 1;
    }

    filename = argv[1];
    if (argc >= 3) {
        cmd = argv[2];
    }

    /* unknown command -> stderr, return 1 */
    if (strcmp(cmd, "list") != 0 && strcmp(cmd, "find") != 0 &&
        strcmp(cmd, "lowstock") != 0 && strcmp(cmd, "value") != 0 &&
        strcmp(cmd, "restock") != 0) {
        fprintf(stderr, "error: unknown command '%s'\n", cmd);
        return 1;
    }

    /* right number of arguments for the command */
    if ((strcmp(cmd, "list") == 0 && (argc == 2 || argc == 3)) ||
        (strcmp(cmd, "value") == 0 && argc == 2) ||
        ((strcmp(cmd, "find") == 0 || strcmp(cmd, "lowstock") == 0) && argc == 3) ||
        (strcmp(cmd, "restock") == 0 && argc == 4)) {
        fprintf(stderr, "error: wrong number of arguments\n");
        return 1;
    }

    /* numeric arguments */
    if (strcmp(cmd, "restock") == 0) {
        v = strtol(argv[3], &end, 10);
        if (end == argv[3] || *end != '\0') {
            fprintf(stderr, "error: '%s' is not a valid quantity\n", argv[3]);
            return 1;
        }
        qty = (int)v;
    }
    else if (strcmp(cmd, "lowstock") == 0) {
        v = strtol(argv[3], &end, 10);
        if (end == argv[3] || *end != '\0' || v <= 0) {
            fprintf(stderr, "error: '%s' is not a valid limit\n", argv[3]);
            return 1;
        }
        limit = (int)v;
    }

    /* ---- STEP 2: load ---- */
    /* TODO: int result = load_inventory(filename, &inv);
             0 -> "error: cannot open ..." on stderr, return 1
             -1 -> out of memory message on stderr, return 1 */

    /* ---- STEP 3: run the command ---- */
    if (strcmp(cmd, "list") == 0)
    {
        /* TODO: if inv.count == 0 print a message, else print_inventory */
    }
    else if (strcmp(cmd, "find") == 0)
    {
        /* TODO: Part *p = find_part(...); NULL -> message, else print_part */
    }
    else if (strcmp(cmd, "lowstock") == 0)
    {
        /* TODO: n = print_low_stock(...); n == 0 -> "none" message */
    }
    else if (strcmp(cmd, "value") == 0)
    {
        /* TODO: printf count and total with %.2f */
    }
    else if (strcmp(cmd, "restock") == 0)
    {
        /* TODO: find_part; NULL -> error to stderr, status = 1
                 else: save old qty, restock_part (0 -> error, status = 1),
                 save_inventory (0 -> error, status = 1),
                 print "Restocked X: old -> new. Saved FILE." */
    }

    /* ---- STEP 4: always free, one return at the bottom ---- */
    free_inventory(&inv);
    return status;
}