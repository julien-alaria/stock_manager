#ifndef PRODUCT_H
#define PRODUCT_H

struct Product {
    int id;
    char *name;
    int quantity;
    double price;
    struct Product *next;
};

struct Product *create_product(int id, const char *name, int quantity, double price);
void free_product(struct Product *product);
void append_product(struct Product **head, struct Product *new_product);
void print_products(const struct Product *head);
void free_products(struct Product *head);
struct Product *find_product(struct Product *head, int id);
int delete_product(struct Product **head, int id);
int count_products(const struct Product *head);
int save_products(const struct Product *head, const char *filename);
struct Product *load_products(const char *filename);

#endif