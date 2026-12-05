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

int count_products(const struct Product *head) {
    int count = 0;
    const struct Product *current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

int save_products(const struct Product *head, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return -1;
    }
    const struct Product *current = head;
    while (current != NULL) {
        fprintf(f, "%d %d %.2f\n%s\n", current->id, current->quantity, current->price,  current->name);
        current = current->next;
    }
    fclose(f);
    return 0;
}

struct Product *load_products(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return NULL;
    }
    struct Product *head = NULL;
    int id;
    char name[50];
    int quantity;
    double price;
    while(fscanf(f, "%d %d %lf", &id, &quantity, &price) == 3) {
        fgetc(f);
        if(fgets(name, sizeof(name), f) == NULL) {
            break;
        }
        name[strcspn(name, "\n")] = '\0';
        struct Product *p = create_product(id, name, quantity, price);
        if (p == NULL) {
            free_products(head);
            fclose(f);
            return NULL;
        }
        append_product(&head, p);
    }
    fclose(f);
    return head;
}