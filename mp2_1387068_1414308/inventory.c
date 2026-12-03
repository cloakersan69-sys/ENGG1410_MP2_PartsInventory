#include "inventory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// William Bailey 1387068

/* Read the inventory file into inv. Allocates room for START_CAPACITY parts,
   then doubles the capacity with realloc each time the array is full.
   Skips a malformed line with a warning on stderr that gives its line number.
   Returns 1 on success, 0 if the file cannot be opened, or -1 if memory runs out.
   On 0 or -1, inv holds no memory: parts is NULL, count and capacity are 0. */
int load_inventory(const char *filename, Inventory *inv) {

    // Starts off by by making the inventory parts empty.
    inv->parts = NULL;
    inv->count = 0;
    inv->capacity = 0;
    
    // Open the file to read to it, fails if the file doesn't exist, remove the fprintf functions only for main.
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }

    /* Here we allocate memory for the parts, we start off with a memory size of START_CAPACITY,
    which is a qauntity of 4, which is the same number of Variables in the Part structure. 
    We also set the capacity of the Inventory struct to 4*/
    inv->parts = malloc(START_CAPACITY * sizeof *inv->parts);
    if (inv->parts == NULL) {
        fclose(fp);
        return -1;
    }
    inv->capacity = START_CAPACITY;

    // Standard reading from a file using fgets
    char line[256];
    int line_no = 0;
    while (fgets(line, sizeof line, fp) != NULL) {
        line_no++;
        Part ps; /* Parse the files contents using sscanf, part_no & name
        are one less than there assinged max length to allow for \0 in there strings. We also accomplish this using a scanset */
        int parse = sscanf(line, "%15[^,],%31[^,],%d,%lf", ps.part_no, ps.name, &ps.qty, &ps.unit_cost);
        if (parse != 4 || ps.qty < 0 || ps.unit_cost < 0) {
            fprintf(stderr, "Line %d Skipped\n", line_no);
            continue;
        }
        /* This if statement is here to double the size of the inventory be reallocting 
        each time the array is full, if the the reallaction is Null
        Set everything back to its initial parts and close.*/ 
        if (inv->count == inv->capacity) {
            int capDouble = inv->capacity * 2;
            Part *inBiggen = realloc(inv->parts, capDouble * sizeof *inBiggen);
            if (inBiggen == NULL) {
                free(inv->parts);
                inv->parts = NULL;
                inv->count = 0;
                inv->capacity = 0;
                fclose(fp);
                return -1;

            }
            inv->parts = inBiggen;
            inv->capacity = capDouble;
        }
        inv->parts[inv->count] = ps;
        inv->count++;
    }

    fclose(fp);
    return 1;

}


/* Free the parts array and set parts to NULL and count and capacity to 0.
   Safe to call on an inventory that holds no memory. */
void free_inventory(Inventory *inv) {

   free(inv->parts);
   inv->parts = NULL;
   inv->count = 0;
   inv->capacity = 0;
   // This just does what we did in load inventory, free and reset so any second call can happen

}

/* Write every part to the file, one per line, in the same format
   load_inventory reads. Returns 1 on success, 0 if the file cannot be
   opened for writing. */
int save_inventory(const char *filename, const Inventory *inv) {

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;

    }
    
    //Ensure that there are commas when doing a formatted print to a csv file else its prevents the code from rereading the file. 
    for (int i = 0; i < inv->count; i++) {
        const Part *ps = &inv->parts[i];
        int write =fprintf(fp, "%s,%s,%d,%.2lf\n", ps->part_no, ps->name, ps->qty, ps->unit_cost);
        if (write < 0) {
            fclose(fp);
            return 0;
        }

    }

    if(fclose(fp) != 0) {
        return 0;
    }
    return 1;


}

/* Print one part on a single line. p must not be NULL. */
void print_part(const Part *p) {

    fprintf(stdout, "%-10s %-30s %6s %5d @ $ %5.2lf\n", p->part_no, p->name, "qty", p->qty, p->unit_cost);

    //no extra print statments needed for this function its all handed in the main file bruhhhh I got to stop doing that
    

}

/* Print every part, one per line, in file order. */
void print_inventory(const Inventory *inv) {

    if (inv->count == 0) {
        return;
    }

    fprintf(stdout,"\n");
    for (int i = 0; i < inv->count; i++) {
        print_part(&inv->parts[i]);
    }
}

// Eric Viloria Brito 1414308
/* Return a pointer to the part whose part_no matches, or NULL if none does.
   The pointer points into inv->parts, so a change through it changes the array. */
Part *find_part(Inventory *inv, const char *part_no)
{
    /* Loop to count, not capacity: only the first count slots hold parts. */
    for (int i = 0; i < inv->count; i++)
    {
        /* strcmp, not ==: == would compare addresses, not the text.
           It is case-sensitive, so r-220 does not match R-220. */
        if (strcmp(inv->parts[i].part_no, part_no) == 0)
        {
            /* Return the address of the element, not a copy, so restock
               changes the real array. */
            return &inv->parts[i];
        }
    }
    /* No part matched. */
    return NULL;
}

/* Add amount to the part's quantity. Returns 1 on success, or 0 and leaves
   the part unchanged if amount is not positive. */
int restock_part(Part *p, int amount)
{
    /*reject bad values to leave p untouched by a negative amount, return 0 to exit out of restock_parts*/
    if (amount <= 0) 
    {
        return 0;
    }
     /* p points into inv->parts,so this changes the real array,not a copy. */
    p->qty += amount;
    return 1;
}
/* Print every part whose quantity is below limit.
   Returns the number of parts printed. */
int print_low_stock(const Inventory *inv, int limit)
{
    int printed = 0; // return of how many are low on stock

 /* Loop to count, not capacity: only the first count slots hold parts. */
    for (int i = 0; i < inv->count; i++)
    {
        if (inv->parts[i].qty < limit)
        {
            /* Pass the address of the element; print_part takes a pointer. */
            print_part(&inv->parts[i]);
            printed++;
        }
    }
    return printed;
}
/* Return the total value of the inventory: the sum of qty * unit_cost.
   An empty inventory gives 0.0 because the loop never runs, so main needs
   no special case to print 0.00. */
double inventory_value(const Inventory *inv)
{
    double total = 0.0;

    /* Loop to count, not capacity: only the first count slots hold parts. */
    for (int i = 0; i < inv->count; i++)
    {
        /* += accumulates; to return it to the total */
        total += inv->parts[i].qty * inv->parts[i].unit_cost;
    }
    return total;
}
