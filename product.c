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

void append_product(struct Product **head, struct Product *new_product) {
    if (new_product == NULL) {
        return;
    }
    if (*head == NULL) {
        *head = new_product;
        return;
    }
    struct Product *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_product;
}

void print_products(const struct Product *head) {
    const struct Product *current = head;
    if (head == NULL) {
        printf("Products list is empty\n");
        return;
    }
    while (current != NULL) {
        printf("%d %s %d %.2f\n", current->id, current->name, current->quantity, current->price);
        current = current->next;
    }
}

void free_products(struct Product *head) {
    struct Product *current = head;
    while (current != NULL) {
        struct Product *next = current->next;
        free_product(current);
        current = next;
    }
}

struct Product *find_product(struct Product *head, int id) {
    struct Product *current = head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int delete_product(struct Product **head, int id) {
    struct Product *previous = NULL;
    struct Product *current = *head;

    while (current != NULL) {
        if (current->id == id) {
            if (previous == NULL) {
                *head = current->next;
            } else {
                previous->next = current->next;
            }
            free_product(current);
            return 0;
        }
        previous = current;
        current = current->next;
    }
    return -1;
}