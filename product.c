#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"

struct Product *create_product(int id, const char *name, int quantity, double price) {
    struct Product *product = malloc(sizeof(struct Product));
    if (product == NULL) {
        return NULL;
    }
    product->name = malloc(strlen(name) +1);
    if (product->name == NULL) {
        free(product);
        return NULL;
    }
    strcpy(product->name, name);
    product->id = id;
    product->quantity = quantity;
    product->price = price;
    product->next = NULL;
    return product;
}

void free_product(struct Product *product) {
    if (product != NULL) {
        free(product->name);
        free(product);
    }
}