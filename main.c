#include <stdio.h>
#include <string.h>
#include "product.h"

static void empty_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int read_int(const char *prompt, int *out) {
    char line[64];
    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    if (strchr(line, '\n') == NULL) {
        empty_buffer();
    }
    if (sscanf(line, "%d", out) != 1) {
        printf("Invalid input\n");
        return -1;
    }
    return 0;
}

static int read_double(const char *prompt, double *out) {
    char line[64];
    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    if (strchr(line, '\n') == NULL) {
        empty_buffer();
    }
    if (sscanf(line, "%lf", out) != 1) {
        printf("Invalid input\n");
        return -1;
    }
    return 0;
}

static int read_string(const char *prompt, char *out, size_t size) {
    printf("%s", prompt);
    if (fgets(out, (int)size, stdin) == NULL) {
        return -1;
    }
    if (strchr(out, '\n') == NULL) {
        empty_buffer();
    }
    out[strcspn(out, "\n")] = '\0';
    if (out[0] == '\0') {
        printf("Invalid input\n");
        return -1;
    }
    return 0;
}

int main(void) {
    struct Product *head = NULL;
    int choice;

    do {
        printf("Menu\n");
        printf("1. Add Product\n");
        printf("2. Show products\n");
        printf("3. Find by id\n");
        printf("4. Delete product\n");
        printf("5. Save\n");
        printf("6. Load\n");
        printf("0. Quit\n");
        if (read_int("Enter your choice : ", &choice) != 0) {
            choice = -1;
        }
        switch (choice) {
            case 1: {
                int id;
                int quantity;
                double price;
                char name[50];

                if (read_int("Id : ", &id) != 0) {
                    break;
                }
                if (read_string("Name : ", name, sizeof(name)) != 0) {
                    break;
                }
                if (read_int("Quantity : ", &quantity) != 0) {
                    break;
                }
                if (read_double("Price : ", &price) != 0) {
                    break;
                }
                if (find_product(head, id) != NULL) {
                    printf("Id already exists\n");
                    break;
                }
                struct Product *p = create_product(id, name, quantity, price);
                if (p == NULL) {
                    printf("malloc failed\n");
                    break;
                }
                append_product(&head, p);
                break;
            }
            case 2:
                print_products(head);
                break;
            case 3: {
                int id;
                if (read_int("Id : ", &id) != 0) {
                    break;
                }
                struct Product *found = find_product(head, id);
                if (found == NULL) {
                    printf("Product not found\n");
                    break;
                }
                printf("%d %s %d %.2f\n", found->id, found->name, found->quantity, found->price);
                break;
            }
            case 4: {
                int id;
                if (read_int("Id : ", &id) != 0) {
                    break;
                }
                if (delete_product(&head, id) == 0) {
                    printf("Deleted\n");
                } else {
                    printf("Product not found\n");
                }
                break;
            }
            case 5:
                if (save_products(head, "products.txt") == 0) {
                    printf("Saved\n");
                } else {
                    printf("Save failed\n");
                }
                break;
            case 6: {
                struct Product *loaded = load_products("products.txt");
                if (loaded == NULL) {
                    printf("Load failed or file empty\n");
                    break;
                }
                free_products(head);
                head = loaded;
                printf("Loaded\n");
                break;
            }

            case 0:
                break;
            default:
                printf("Invalid choice\n");
               
        }
    } while (choice != 0);

    free_products(head);
    return 0;
}