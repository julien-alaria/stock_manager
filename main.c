#include <stdio.h>
#include <string.h>
#include "product.h"

int main(void) {
    struct Product *head = NULL;
    const char *names[3] = {"Product1", "Product2", "Product3"};
    int quantity[3] = {1, 2, 3};
    double price[3] = {1.5, 2.5, 3.5};

    for (int i = 0; i < 3; i++) {
        struct Product *p = create_product(i+1, names[i], quantity[i], price[i]);
        if (p == NULL) {
            printf("Malloc failed\n");
            free_products(head);
            return 1;
        }
        append_product(&head, p);
    }

    print_products(head);

    free_products(head);
    return 0;
}