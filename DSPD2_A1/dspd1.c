#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


// Item structure
typedef struct Item {
    int item_id;
    char item_name[50];
    int quantity;
    char expiry_date[20];
    int threshold_quantity;
    struct Item* next;
} Item;

// Aisle structure
typedef struct Aisle {
    int aisle_number;
    Item* items;
    struct Aisle* next;
} Aisle;

// Linked list for bills
typedef struct Bill {
    int item_id;
    int quantity;
    struct Bill* next;
} Bill;

Aisle* aisles[5] = { NULL };




// Function prototypes
void addOrUpdateItem(int aisle_number, int item_id, const char* item_name, int quantity, const char* expiry_date, int threshold_quantity);
void deleteItem(int aisle_number, int item_id);
void addOrUpdateAisle(int aisle_number);
void deleteAisle(int aisle_number);
int checkAvailability(int item_id, int quantity, const char* expiry_date);
void generateThresholdMessage();
void generateExpiryMessage();
void generateReadyToEatMessage();
void mergeAisles(int aisle1_number, int aisle2_number);
void itemsBoughtTogether(int item_id);




// Function to add or update an item in the linked list
void addOrUpdateItem(int aisle_number, int item_id, const char* item_name, int quantity, const char* expiry_date, int threshold_quantity) {
    Item* new_item = malloc(sizeof(Item));
    new_item->item_id = item_id;
    strcpy(new_item->item_name, item_name);
    new_item->quantity = quantity;
    strcpy(new_item->expiry_date, expiry_date);
    new_item->threshold_quantity = threshold_quantity;
    new_item->next = NULL;

    Aisle* current = aisles[aisle_number - 1];
    if (current == NULL) {
        aisles[aisle_number - 1] = malloc(sizeof(Aisle));
        aisles[aisle_number - 1]->aisle_number = aisle_number;
        aisles[aisle_number - 1]->items = new_item;
        aisles[aisle_number - 1]->next = NULL;
    } else {
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = malloc(sizeof(Aisle));
        current->next->aisle_number = aisle_number;
        current->next->items = new_item;
        current->next->next = NULL;
    }
}




// Function to delete an item from the linked list
void deleteItem(int aisle_number, int item_id) {
    Aisle* current = aisles[aisle_number - 1];
    while (current != NULL) {
        Item* prev = NULL;
        Item* item = current->items;
        while (item != NULL) {
            if (item->item_id == item_id) {
                if (prev == NULL) {
                    current->items = item->next;
                } else {
                    prev->next = item->next;
                }
                free(item);
                return;
            }
            prev = item;
            item = item->next;
        }
        current = current->next;
    }
}




// Function to add or update an aisle in the linked list
void addOrUpdateAisle(int aisle_number) {
    Aisle* current = aisles[aisle_number - 1];
    if (current == NULL) {
        aisles[aisle_number - 1] = malloc(sizeof(Aisle));
        aisles[aisle_number - 1]->aisle_number = aisle_number;
        aisles[aisle_number - 1]->items = NULL;
        aisles[aisle_number - 1]->next = NULL;
    }
}




// Function to delete an aisle from the linked list
void deleteAisle(int aisle_number) {
    Aisle* current = aisles[aisle_number - 1];
    if (current != NULL) {
        aisles[aisle_number - 1] = current->next;
        free(current);
    }
}




// Function to check the availability of a particular item
    int checkAvailability(int item_id, int quantity, const char* expiry_date) {
    Aisle* current = aisles[item_id - 1];
    while (current != NULL) {
        Item* item = current->items;
        while (item != NULL) {
            if (item->item_id == item_id && item->quantity >= quantity && strcmp(item->expiry_date, expiry_date) > 0) {
                return 1; // Item is available
            }
            item = item->next;
        }
        current = current->next;
    }
    return 0; // Item is not available
}




// Function to generate a message when an item goes beyond its threshold quantity
void generateThresholdMessage() {
    for (int i = 0; i < 5; i++) {
        Aisle* current = aisles[i];
        while (current != NULL) {
            Item* item = current->items;
            while (item != NULL) {
                if (item->quantity > item->threshold_quantity) {
                    printf("Item %s in aisle %d has quantity %d, which exceeds the threshold quantity %d. Order soon!\n",
                        item->item_name, current->aisle_number, item->quantity, item->threshold_quantity);
                }
                item = item->next;
            }
            current = current->next;
        }
    }
}




// Function to generate a message for ready-to-eat items with expiry within one week
void generateExpiryMessage() {
    time_t now;
    time(&now);
    struct tm *current_time = localtime(&now);
    current_time->tm_mday += 7; // Add 7 days
    mktime(current_time);

    for (int i = 0; i < 5; i++) {
        Aisle* current = aisles[i];
        while (current != NULL) {
            Item* item = current->items;
            while (item != NULL) {
                struct tm expiry_tm;
                strptime(item->expiry_date, "%Y-%m-%d", &expiry_tm);
                if (difftime(mktime(&expiry_tm), mktime(current_time)) < 0) {
                    printf("Item %s in aisle %d with expiry date %s is approaching within one week.\n",
                        item->item_name, current->aisle_number, item->expiry_date);
                }
                item = item->next;
            }
            current = current->next;
        }
    }
}



// Function to generate a message for dairy products likely to expire within one day
void generateReadyToEatMessage() {
    time_t now;
    time(&now);
    struct tm* current_time = localtime(&now);
    current_time->tm_mday += 1; // Add 1 day
    mktime(current_time);

    for (int i = 0; i < 5; i++) {
        Aisle* current = aisles[i];
        while (current != NULL) {
            Item* item = current->items;
            while (item != NULL) {
                if (strcmp(item->expiry_date, asctime(current_time)) == 0) {
                    printf("Item %s in aisle %d is a dairy product and is likely to expire within one day.\n",
                           item->item_name, current->aisle_number);
                }
                item = item->next;
            }
            current = current->next;
        }
    }
}




// Function to merge two aisles into one
void mergeAisles(int aisle1_number, int aisle2_number) {
    Aisle* aisle1 = aisles[aisle1_number - 1];
    Aisle* aisle2 = aisles[aisle2_number - 1];

    // Find the last node of aisle1
    while (aisle1->next != NULL) {
        aisle1 = aisle1->next;
    }

    // Merge items from aisle2 to aisle1
    aisle1->next = aisle2->items;
    aisle1->next->aisle_number = aisle1_number;

    // Delete aisle2
    deleteAisle(aisle2_number);
}




// Function to find items that are often bought together with a given item
void itemsBoughtTogether(int item_id) {
    // Create a hash table to store the count of items bought together
    // Assuming item_id is within a valid range, you can adjust the size of the hash table based on the range of item_ids
    const int TABLE_SIZE = 1000;
    int hash_table[TABLE_SIZE] = {0};

    // Iterate through all the items in all the aisles to find items bought together
    for (int i = 0; i < 5; i++) {
        Aisle* current = aisles[i];
        while (current != NULL) {
            Item* item = current->items;
            while (item != NULL) {
                if (item->item_id != item_id) { // Exclude the given item
                    hash_table[item->item_id % TABLE_SIZE]++;
                }
                item = item->next;
            }
            current = current->next;
        }
    }

    // Find the items most frequently bought together with the given item
    int max_count = 0;
    int frequent_item_id = -1;
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (hash_table[i] > max_count) {
            max_count = hash_table[i];
            frequent_item_id = i;
        }
    }

    if (frequent_item_id != -1) {
        printf("Item %d is often bought together with item %d.\n", frequent_item_id, item_id);
    } else {
        printf("No items are frequently bought together with item %d.\n", item_id);
    }
}



int main() {
    FILE* input_file = fopen("file01.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input from file and build the aisles and items
    int aisle_number, item_id, quantity, threshold_quantity;
    char item_name[50], expiry_date[20];

    while (fscanf(input_file, "%d %d %s %d %s %d", &aisle_number, &item_id, item_name, &quantity, expiry_date, &threshold_quantity) != EOF) {
        addOrUpdateAisle(aisle_number);
        addOrUpdateItem(aisle_number, item_id, item_name, quantity, expiry_date, threshold_quantity);
    }

    fclose(input_file);

    // Perform operations and write output to file
    FILE* output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }

    generateThresholdMessage(output_file);
    generateExpiryMessage(output_file);
    generateReadyToEatMessage(output_file);
    
    fclose(output_file);


    

    return 0;
}