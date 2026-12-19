#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    size_t count;
    size_t capacity;
} Header;

typedef struct {
    char name[50];
    int price;
} Item;

Item *create_item(char name[], const int price)
{
    Item *item = malloc(sizeof(Item));
    strcpy(item->name, name);
    item->price = price;

    return item;
}

void freeItemMem(Item *item)
{
    free(item);
}

Item *storage_init(size_t init_capacity)
{
    Header *header = malloc(sizeof(Item)*init_capacity + sizeof(Header));
    header->count = 0;
    header->capacity = init_capacity;
    Item *storage = (Item*)(header + 1);
    return storage;
}

void storage_push(Item **storage, Item *item)
{
    Header *header = (Header*)*storage - 1;
    if(header->count >= header->capacity){
        header->capacity *= 2;
        header = realloc(header, sizeof(Item)*header->capacity + sizeof(Header));
        *storage = (Item*)(header + 1);
    }
    (*storage)[header->count++] = *item;
}

void storage_remove(Item **storage, int index)
{
    Header *header = (Header*)*storage - 1;
    if(index >= header->count) return;

    for(int i = index; i < (header->count - 1); i++){
        (*storage)[i] = (*storage)[i + 1];
    }

    header->count--;
}

size_t storage_len(Item *storage)
{
    Header *header = (Header*)storage - 1;
    return header->count;    
}

void storage_free(Item **storage)
{
    Header *header = (Header*)*storage - 1;
    free(header);
}

void addItem()
{
    char name[50];
    int price;

    printf("Digit the data of the item which you want to store.\n");

    printf("Name: ");
    scanf("%s", &name);

    printf("Price (in cents): ");
    scanf("%d", &price);

    // TODO: Add Item on a storage structure
}

int main()
{
    char TITLE[] = "WISHLIST PRICE CALCULATOR";
    char option;

    printf("%s\n\n", TITLE);
    printf("This is your wishlist stuff calculator!\n");

    Item *items = storage_init(1);

    Item *i1 = create_item("Jesse", 60);
    Item *i2 = create_item("Wagner", 120);

    storage_push(&items, i1);
    storage_push(&items, i2);
    freeItemMem(i1);
    freeItemMem(i2);

    for(int i = 0; i < storage_len(items); i++){
        Header *header = (Header*)items - 1;
        printf("Capacity: %d -- Count: %d\n", header->capacity, header->count);
        Item item = items[i];
        printf("%d. Name: %s - Price: %d\n", i, item.name, item.price);
    }

    printf("\n");

    Item *i3 = create_item("Kakarot", 800);
    Item *i4 = create_item("Veronica", 25);

    storage_push(&items, i3);
    storage_push(&items, i4);
    freeItemMem(i3);
    freeItemMem(i4);

    for(int i = 0; i < storage_len(items); i++){
        Header *header = (Header*)items - 1;
        printf("Capacity: %d -- Count: %d\n", header->capacity, header->count);
        Item item = items[i];
        printf("%d. Name: %s - Price: %d\n", i, item.name, item.price);
    }

    printf("\n");

    storage_remove(&items, 1);

    for(int i = 0; i < storage_len(items); i++){
        Header *header = (Header*)items - 1;
        printf("Capacity: %d -- Count: %d\n", header->capacity, header->count);
        Item item = items[i];
        printf("%d. Name: %s - Price: %d\n", i, item.name, item.price);
    }

    storage_free(&items);

    // while(1){
    //     printf("Press A to ADD, L to LIST or R to REMOVE items: ");
    //     scanf(" %c", &option);

    //     switch (toupper(option))
    //     {
    //     case "A":
    //         /* code */
    //         break;
        
    //     case "R":
    //         /* code */
    //         break;

    //     case "L":
    //         /* code */
    //         break;
        
    //     default:
    //         printf("No valid option, please, try again");
    //         continue;
    //     }

    //     return 0;
    // }
}