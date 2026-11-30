#include <stdio.h>
#include <string.h>
#include "product.h"

int main(void) {
    struct Product *p = create_product(1, "product1", 1, 10.50);
    if (p == NULL) {
        printf("Malloc failed\n");
        return 1;
    }

    printf("%d %s %d %.2f\n", p->id, p->name, p->quantity, p->price);
    free_product(p);
    return 0;
}