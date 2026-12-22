#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "arrlist.h"

typedef struct {
    char name[50];
    int price;
} Item;

// Function to clean stdin buffer
void clean_stdin(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

Item* create_item(char *name, const int price)
{
    Item *item = malloc(sizeof(Item));
    snprintf(item->name, sizeof(item->name), "%s", name);
    item->price = price;

    return item;
}

void add_item(Item **storage)
{
    char name[50];
    int price;
    clean_stdin();

    while(1){
        printf("Digit the data of the item which you want to store.\n");

        printf("Name: ");
        if(fgets(name, sizeof(name), stdin) != NULL){
            name[strcspn(name, "\n")] = '\0';
            printf("Readed: %s", name);
        };

        if(strcmp(name, "") == 0){
            printf("Name is required! Please type something.\n");
            continue;
        }

        printf("\n");

        printf("Price (in cents): ");
        scanf("%d", &price);
        clean_stdin();

        Item *item = create_item(name, price);
        arrlist_push(*storage, *item);

        free(item);
        break;
    }
}

void remove_item(Item **storage)
{
    int index;

    printf("Type the index of the item you want to remove: ");
    scanf("%d", &index);

    if(index >= arrlist_len(*storage)){
        printf("Item not found.\n");
        return;
    }

    arrlist_remove(*storage, index);
}

int calculate_total_cents(Item *storage)
{
    int sum = 0;
    size_t len = arrlist_len(storage);

    for(int i = 0; i < len; i++){
        sum += storage[i].price;
    }
    return sum;
}

void list_items(Item **storage)
{
    if(storage == NULL) return;
    
    size_t len = arrlist_len(*storage);
    for(int i = 0; i < len; i++){
        Item item = (*storage)[i];
        printf("%d. %s - %d cents\n", i, item.name, item.price);
    }

    printf("The total price of your shopping list is %d cents\n", calculate_total_cents(*storage));
}

int main()
{
    char TITLE[] = "WISHLIST PRICE CALCULATOR";
    char option;

    bool running = true;

    Item *storage = NULL;

    printf("%s\n\n", TITLE);
    printf("This is your wishlist stuff calculator!\n");

    while(running){
        printf("Press A to ADD items, L to LIST items, R to REMOVE items, C to CALCULATE total price or Q to QUIT program: ");
        scanf(" %c", &option);

        switch (toupper(option))
        {
        case 'A':
            add_item(&storage);
            break;
        
        case 'R':
            remove_item(&storage);
            break;

        case 'L':
            list_items(&storage);
            break;

        case 'C':
            printf("The total price of your shopping list is %d cents\n", calculate_total_cents(storage));
            break;

        case 'Q':
            printf("Quitting...\n");
            running = false;
            break;
        
        default:
            printf("No valid option, please, try again");
            continue;
        }
    }

    return 0;
}