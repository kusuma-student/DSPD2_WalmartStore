#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<math.h>
#include<time.h>

// Structure for an item
typedef struct Item {
    int item_id;
    char item_name[50];
    int quantity;
    char expiry_date[20];
    int threshold_quantity;
    int is_ready_to_eat; // 1 if ready-to-eat, 0 otherwise
    int aisle_id; // Aisle identifier
} Item;

// Structure for an AVL tree node
typedef struct Node {
    Item item;
    struct Node* left;
    struct Node* right;
    int height;
    int frequency;
} Node;

// Structure for an aisle
typedef struct Aisle {
    int aisle_number;
    char aisle_name[50];
    Node* root;
} Aisle;

// Structure for a bill
typedef struct Bill {
    int bill_number;
    // Add other bill details as needed
} Bill;

// Function prototypes
Node* newNode(Item item);
int getHeight(Node* node);
int getBalance(Node* node);
Node* rightRotate(Node* y);
Node* leftRotate(Node* x);
Node* insertNode(Node* node, Item item);
void addItem(Aisle* aisle, Item item);
void updateItem(Aisle* aisle, int item_id, Item item);
Node* deleteNode(Node* root, int key);
void deleteItem(Aisle* aisle, int item_id);
void addOrUpdateAisle(Aisle* aisles, int aisle_number, const char* aisle_name);
void deleteAisle(Aisle* aisles, int aisle_number);
int checkAvailability(Node* root, int item_id, int quantity, const char* expiry_date);
void checkThreshold(Node* node,FILE* output_file);
void checkExpiry(Node* node,FILE* output_file);
void mergeAisles(Node* root1, Node* root2, Node** mergedRoot);
void printAisle(Node* root);
void findFrequentItems(Node* root, int item_id, int* frequentItems, int* index);
void printFrequentItems(Node* root, int item_id);
void searchItemsInRange(Node* root, int aisle_id, int start_id, int end_id);




// Function to create a new node
Node* newNode(Item item) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->item = item;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}



// Function to get the height of a node
int getHeight(Node* node) {
    if (node == NULL)
        return 0;
    return node->height;
}



// Function to get the balance factor of a node
int getBalance(Node* node) {
    if (node == NULL)
        return 0;
    return getHeight(node->left) - getHeight(node->right);
}



// Right rotate function
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T = x->right;

    x->right = y;
    y->left = T;

    y->height = 1 + fmax(getHeight(y->left), getHeight(y->right));
    x->height = 1 + fmax(getHeight(x->left), getHeight(x->right));

    return x;
}



// Left rotate function
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T = y->left;

    y->left = x;
    x->right = T;

    x->height = 1 + fmax(getHeight(x->left), getHeight(x->right));
    y->height = 1 + fmax(getHeight(y->left), getHeight(y->right));

    return y;
}



// Function to insert a node into the AVL tree
Node* insertNode(Node* node, Item item) {
    if (node == NULL)
        return newNode(item);

    if (item.item_id < node->item.item_id)
        node->left = insertNode(node->left, item);
    else if (item.item_id > node->item.item_id)
        node->right = insertNode(node->right, item);
    else
        return node;

    node->height = 1 + fmax(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && item.item_id < node->left->item.item_id)
        return rightRotate(node);

    if (balance < -1 && item.item_id > node->right->item.item_id)
        return leftRotate(node);

    if (balance > 1 && item.item_id > node->left->item.item_id) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && item.item_id < node->right->item.item_id) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}




// Function to add an item to an aisle
void addItem(Aisle* aisle, Item item) {
    aisle->root = insertNode(aisle->root, item);
}




// Function to delete a node from the AVL tree
Node* deleteNode(Node* root, int key) {
    if (root == NULL)
        return root;

    if (key < root->item.item_id)
        root->left = deleteNode(root->left, key);
    else if (key > root->item.item_id)
        root->right = deleteNode(root->right, key);
    else {
        // Node with only one child or no child
        if (root->left == NULL || root->right == NULL) {
            Node* temp = root->left ? root->left : root->right;
            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else
                *root = *temp; // Copy the contents of the non-empty child
            free(temp);
        } else {
            // Node with two children: Get the inorder successor (smallest in the right subtree)
            Node* temp = root->right;
            while (temp->left != NULL)
                temp = temp->left;
            // Copy the inorder successor's data to this node
            root->item = temp->item;
            // Delete the inorder successor
            root->right = deleteNode(root->right, temp->item.item_id);
        }
    }

    // If the tree had only one node, then return
    if (root == NULL)
        return root;

    // Update the height of the current node
    root->height = 1 + fmax(getHeight(root->left), getHeight(root->right));

    // Get the balance factor of this node
    int balance = getBalance(root);

    // Left Left Case
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // Left Right Case
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right Right Case
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // Right Left Case
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}




// Function to delete an item from an aisle
void deleteItem(Aisle* aisle, int item_id) {
    aisle->root = deleteNode(aisle->root, item_id);
}





// Function to add or update an aisle
void addOrUpdateAisle(Aisle* aisles, int aisle_number, const char* aisle_name) {
    // Check if the aisle already exists
    int found = 0;
    for (int i = 0; i < 5; i++) {
        if (aisles[i].aisle_number == aisle_number) {
            found = 1;
            // Update the aisle name if it exists
            strcpy(aisles[i].aisle_name, aisle_name);
            break;
        }
    }

    // If the aisle doesn't exist, add a new aisle
    if (!found) {
        for (int i = 0; i < 5; i++) {
            if (aisles[i].aisle_number == 0) {
                aisles[i].aisle_number = aisle_number;
                strcpy(aisles[i].aisle_name, aisle_name);
                aisles[i].root = NULL;
                break;
            }
        }
    }
}




// Function to delete an aisle
void deleteAisle(Aisle* aisles, int aisle_number) {
    for (int i = 0; i < 5; i++) {
        if (aisles[i].aisle_number == aisle_number) {
            aisles[i].aisle_number = 0;
            aisles[i].root = NULL;
            break;
        }
    }
}




// Function to check availability of an item for a specific quantity and expiry date
int checkAvailability(Node* root, int item_id, int quantity, const char* expiry_date) {
    if (root == NULL)
        return 0;

    if (item_id < root->item.item_id)
        return checkAvailability(root->left, item_id, quantity, expiry_date);
    else if (item_id > root->item.item_id)
        return checkAvailability(root->right, item_id, quantity, expiry_date);
    else {
        // Item found, check quantity and expiry date
        if (root->item.quantity >= quantity && strcmp(root->item.expiry_date, expiry_date) >= 0)
            return 1; // Item is available
        else
            return 0; // Item is not available
    }
}


// Function to check if an item's quantity exceeds its threshold and generate a message
void checkThreshold(Node* node, FILE* output_file) {
    if (node == NULL)
        return;

    checkThreshold(node->left, output_file);

    if (node->item.quantity > node->item.threshold_quantity) {
        fprintf(output_file, "Item '%s' with ID %d has exceeded its threshold quantity. Please order soon.\n", node->item.item_name, node->item.item_id);
    }

    checkThreshold(node->right, output_file);
}

// Function to check if the expiry date of a ready-to-eat item is within one week
void checkExpiry(Node* node, FILE* output_file) {
    if (node == NULL)
        return;

    checkExpiry(node->left, output_file);

    // Check if the item is ready-to-eat and expiry date is within one week
    if (node->item.is_ready_to_eat == 1) {
        struct tm expiry_tm;
        memset(&expiry_tm, 0, sizeof(expiry_tm));
        strptime(node->item.expiry_date, "%Y-%m-%d", &expiry_tm);

        time_t current_time = time(NULL);
        struct tm* current_tm = localtime(&current_time);

        time_t expiry_time = mktime(&expiry_tm);
        double diff_days = difftime(expiry_time, current_time) / (60 * 60 * 24);

        if (diff_days <= 7 && diff_days >= 0) {
            fprintf(output_file, "Item '%s' with ID %d is ready-to-eat and will expire within one week (%.0f days left).\n",
                   node->item.item_name, node->item.item_id, diff_days);
        }
    }

    checkExpiry(node->right, output_file);
}




// Function to merge two aisles into a single aisle
void mergeAisles(Node* root1, Node* root2, Node** mergedRoot) {
    if (root1 == NULL && root2 == NULL)
        return;

    if (root1 != NULL) {
        mergeAisles(root1->left, NULL, mergedRoot);
        addItem(mergedRoot, root1->item);
        mergeAisles(root1->right, NULL, mergedRoot);
    }

    if (root2 != NULL) {
        mergeAisles(root2->left, NULL, mergedRoot);
        addItem(mergedRoot, root2->item);
        mergeAisles(root2->right, NULL, mergedRoot);
    }
}


// Function to print the merged aisle to a file
void printAisleToFile(Node* root, FILE* output_file) {
    if (root == NULL)
        return;

    printAisleToFile(root->left, output_file);
    fprintf(output_file, "Item ID: %d, Item Name: %s\n", root->item.item_id, root->item.item_name);
    printAisleToFile(root->right, output_file);
}




// Function to find frequent items bought with a given item_id
void findFrequentItems(Node* root, int item_id, int* frequentItems, int* index) {
    if (root == NULL)
        return;

    if (root->item.item_id == item_id) {
        // Traverse left subtree
        if (root->left != NULL) {
            findFrequentItems(root->left, item_id, frequentItems, index);
        }
        // Traverse right subtree
        if (root->right != NULL) {
            findFrequentItems(root->right, item_id, frequentItems, index);
        }
        return;
    }

    if (root->item.item_id < item_id) {
        findFrequentItems(root->right, item_id, frequentItems, index);
    } else {
        findFrequentItems(root->left, item_id, frequentItems, index);
    }

    // Check if the current item is frequently bought with the given item_id
    if (root->frequency > 0) {
        frequentItems[*index] = root->item.item_id;
        (*index)++;
    }
}




// Function to print frequent items bought with a given item_id
void printFrequentItems(Node* root, int item_id) {
    int frequentItems[100]; // Assuming there can be at most 100 frequent items
    int index = 0;
    findFrequentItems(root, item_id, frequentItems, &index);

    printf("Frequent items bought with item %d:\n", item_id);
    for (int i = 0; i < index; i++) {
        printf("%d\n", frequentItems[i]);
    }
}




// Function to search and print items within a range of item IDs in a specific aisle
void searchItemsInRange(Node* root, int aisle_id, int start_id, int end_id) {
    if (root == NULL)
        return;

    searchItemsInRange(root->left, aisle_id, start_id, end_id);

    if (root->item.aisle_id == aisle_id && root->item.item_id >= start_id && root->item.item_id <= end_id) {
        printf("Item ID: %d\n", root->item.item_id);
        printf("Item Name: %s\n", root->item.item_name);
        printf("Quantity: %d\n", root->item.quantity);
        printf("Expiry Date: %s\n", root->item.expiry_date);
        printf("Threshold Quantity: %d\n", root->item.threshold_quantity);
        printf("Aisle ID: %d\n\n", root->item.aisle_id);
    }

    searchItemsInRange(root->right, aisle_id, start_id, end_id);
}

int main() {
    FILE* input_file = fopen("file002.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }


    // Read input from file and build the aisles and items
    Aisle aisles[5];
    for (int i = 0; i < 5; i++) {
        aisles[i].aisle_number = 0;
        aisles[i].root = NULL;
    }

    int aisle_number, item_id, quantity, threshold_quantity;
    char item_name[50], expiry_date[20];

    while (fscanf(input_file, "%d %d %s %d %s %d", &aisle_number, &item_id, item_name, &quantity, expiry_date, &threshold_quantity) != EOF) {
        addOrUpdateAisle(aisles, aisle_number, "Aisle Name"); // You need to provide the aisle name
        Item item;
        item.item_id = item_id;
        strcpy(item.item_name, item_name);
        item.quantity = quantity;
        strcpy(item.expiry_date, expiry_date);
        item.threshold_quantity = threshold_quantity;
        addItem(&aisles[aisle_number - 1], item);
    }

    fclose(input_file);

    // Perform operations and write output to file
    FILE* output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
    printf("Error opening output file.\n");
    return 1;   
    }

    for (int i = 0; i < 5; i++) {
        if (aisles[i].aisle_number != 0) {
        checkThreshold(aisles[i].root, output_file);
        checkExpiry(aisles[i].root, output_file);
        }
    }

    fclose(output_file);

    return 0;
}