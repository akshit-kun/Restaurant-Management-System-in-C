/*
 * Restaurant Management System
 * This program implements a complete restaurant management system using various data structures:
 * - Arrays: For menu items and tables
 * - Linked Lists: For customer waiting list
 * - Queue: For order processing
 * - Stack: For completed order history
 * - Binary Search Tree: For inventory management
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <stdbool.h>
 #include <time.h>
 
 #define MAX_NAME 50
 #define MAX_MENU_ITEMS 100
 #define MAX_TABLES 20
 #define MAX_ORDERS 500
 #define MAX_DESCRIPTION 200
 
 // -------- Structures --------
 
 // Food Item Structure (for menu)
 typedef struct {
     int id;
     char name[MAX_NAME];
     char description[MAX_DESCRIPTION];
     float price;
     char category[20];
     bool available;
 } MenuItem;
 
 // Table Structure
 typedef struct {
     int tableNumber;
     bool occupied;
     int customerCount;
     float bill;
     time_t occupiedSince;
 } Table;
 
 // Order Structure
 typedef struct {
     int orderId;
     int tableNumber;
     int itemId;
     int quantity;
     bool isCompleted;
     time_t orderTime;
 } Order;
 
 // Node for Linked List (Customer Waiting List)
 typedef struct CustomerNode {
     int id;
     char name[MAX_NAME];
     int partySize;
     char phoneNumber[15];
     time_t arrivalTime;
     struct CustomerNode* next;
 } CustomerNode;
 
 // Node for Binary Search Tree (Inventory)
 typedef struct InventoryNode {
     int itemId;
     char itemName[MAX_NAME];
     int quantity;
     struct InventoryNode* left;
     struct InventoryNode* right;
 } InventoryNode;
 
 // -------- Global Variables --------
 MenuItem menuItems[MAX_MENU_ITEMS];
 int menuItemCount = 0;
 
 Table tables[MAX_TABLES];
 int tableCount = 0;
 
 // Queue for orders (using array implementation)
 Order orderQueue[MAX_ORDERS];
 int queueFront = -1;
 int queueRear = -1;
 
 // Stack for completed orders (using array implementation)
 Order orderHistory[MAX_ORDERS];
 int historyTop = -1;
 
 // Linked list head for waiting list
 CustomerNode* waitingListHead = NULL;
 
 // BST root for inventory
 InventoryNode* inventoryRoot = NULL;
 
 // -------- Function Declarations --------
 
 // Menu Item Functions
 void initializeMenu();
 void displayMenu();
 void addMenuItem();
 void updateMenuItem();
 void removeMenuItem();
 
 // Table Functions
 void initializeTables();
 void displayTables();
 void occupyTable();
 void releaseTable();
 
 // Order Queue Functions
 bool isQueueEmpty();
 bool isQueueFull();
 void enqueueOrder(Order order);
 Order dequeueOrder();
 void displayOrderQueue();
 void processOrder();
 
 // Order History Stack Functions
 bool isStackEmpty();
 bool isStackFull();
 void pushToHistory(Order order);
 Order popFromHistory();
 void displayOrderHistory();
 
 // Waiting List Linked List Functions
 void addToWaitingList();
 void removeFromWaitingList();
 void displayWaitingList();
 
 // Inventory BST Functions
 InventoryNode* createInventoryNode(int id, char* name, int quantity);
 InventoryNode* insertInventory(InventoryNode* root, int id, char* name, int quantity);
 InventoryNode* findInventoryItem(InventoryNode* root, int id);
 void updateInventory(int itemId, int quantity);
 void displayInventory(InventoryNode* root);
 void initializeInventory();
 void freeInventoryTree(InventoryNode* root);
 
 // Main Menu Functions
 void displayMainMenu();
 void menuManagement();
 void tableManagement();
 void orderManagement();
 void waitingListManagement();
 
 // Main Menu Function
 void displayMainMenu();
 
 // -------- Implementation of Functions --------
 
 // Menu Item Functions
 void initializeMenu() {
     // Add some sample menu items
     strcpy(menuItems[0].name, "Burger");
     strcpy(menuItems[0].description, "Juicy beef patty with fresh lettuce, tomato, and special sauce on a brioche bun");
     menuItems[0].id = 101;
     menuItems[0].price = 9.99;
     strcpy(menuItems[0].category, "Main");
     menuItems[0].available = true;
     
     strcpy(menuItems[1].name, "Pizza");
     strcpy(menuItems[1].description, "Handcrafted pizza with tomato sauce, mozzarella, and fresh basil");
     menuItems[1].id = 102;
     menuItems[1].price = 12.99;
     strcpy(menuItems[1].category, "Main");
     menuItems[1].available = true;
     
     strcpy(menuItems[2].name, "French Fries");
     strcpy(menuItems[2].description, "Crispy golden fries seasoned with sea salt");
     menuItems[2].id = 103;
     menuItems[2].price = 4.99;
     strcpy(menuItems[2].category, "Side");
     menuItems[2].available = true;
     
     strcpy(menuItems[3].name, "Soda");
     strcpy(menuItems[3].description, "Ice-cold refreshing soda of your choice");
     menuItems[3].id = 104;
     menuItems[3].price = 2.99;
     strcpy(menuItems[3].category, "Beverage");
     menuItems[3].available = true;
     
     strcpy(menuItems[4].name, "Ice Cream");
     strcpy(menuItems[4].description, "Creamy vanilla ice cream with chocolate sauce");
     menuItems[4].id = 105;
     menuItems[4].price = 5.99;
     strcpy(menuItems[4].category, "Dessert");
     menuItems[4].available = true;
     
     menuItemCount = 5;
 }
 
 void displayMenu() {
     printf("\n=================== RESTAURANT MENU ===================\n");
     
     // First display menu by categories
     const char* categories[] = {"Main", "Side", "Beverage", "Dessert"};
     int numCategories = sizeof(categories) / sizeof(categories[0]);
     
     for (int c = 0; c < numCategories; c++) {
         bool categoryPrinted = false;
         
         // Print items in this category
         for (int i = 0; i < menuItemCount; i++) {
             if (strcmp(menuItems[i].category, categories[c]) == 0 && menuItems[i].available) {
                 if (!categoryPrinted) {
                     printf("\n----- %s -----\n", categories[c]);
                     categoryPrinted = true;
                 }
                 
                 printf("[%d] %-20s $%.2f\n", menuItems[i].id, menuItems[i].name, menuItems[i].price);
                 printf("    %s\n", menuItems[i].description);
             }
         }
     }
     
     printf("\n=====================================================\n");
     
     // Display unavailable items separately
     bool hasUnavailable = false;
     for (int i = 0; i < menuItemCount; i++) {
         if (!menuItems[i].available) {
             if (!hasUnavailable) {
                 printf("\n----- Currently Unavailable -----\n");
                 hasUnavailable = true;
             }
             printf("[%d] %-20s $%.2f (%s)\n", 
                    menuItems[i].id, 
                    menuItems[i].name, 
                    menuItems[i].price,
                    menuItems[i].category);
         }
     }
 }
 
 void addMenuItem() {
     if (menuItemCount >= MAX_MENU_ITEMS) {
         printf("Cannot add more items. Menu is full.\n");
         return;
     }
     
     MenuItem newItem;
     
     printf("Enter item ID: ");
     scanf("%d", &newItem.id);
     
     // Check if ID already exists
     for (int i = 0; i < menuItemCount; i++) {
         if (menuItems[i].id == newItem.id) {
             printf("Item ID already exists. Please try again.\n");
             return;
         }
     }
     
     printf("Enter item name: ");
     scanf(" %[^\n]", newItem.name);
     
     printf("Enter item description: ");
     scanf(" %[^\n]", newItem.description);
     
     printf("Enter price: ");
     scanf("%f", &newItem.price);
     
     printf("Enter category (Main/Side/Beverage/Dessert): ");
     scanf(" %[^\n]", newItem.category);
     
     newItem.available = true;
     
     menuItems[menuItemCount++] = newItem;
     printf("Menu item added successfully!\n");
     
     // Also add to inventory
     inventoryRoot = insertInventory(inventoryRoot, newItem.id, newItem.name, 20); // Default 20 quantity
 }
 
 void updateMenuItem() {
     int id, choice;
     bool found = false;
     int index;
     
     printf("Enter item ID to update: ");
     scanf("%d", &id);
     
     for (index = 0; index < menuItemCount; index++) {
         if (menuItems[index].id == id) {
             found = true;
             break;
         }
     }
     
     if (!found) {
         printf("Item not found.\n");
         return;
     }
     
     printf("\n1. Update name\n");
     printf("2. Update price\n");
     printf("3. Update category\n");
     printf("4. Toggle availability\n");
     printf("Enter choice: ");
     scanf("%d", &choice);
     
     switch (choice) {
         case 1:
             printf("Enter new name: ");
             scanf(" %[^\n]", menuItems[index].name);
             break;
         case 2:
             printf("Enter new price: ");
             scanf("%f", &menuItems[index].price);
             break;
         case 3:
             printf("Enter new category: ");
             scanf(" %[^\n]", menuItems[index].category);
             break;
         case 4:
             menuItems[index].available = !menuItems[index].available;
             printf("Item is now %s.\n", menuItems[index].available ? "available" : "unavailable");
             break;
         default:
             printf("Invalid choice.\n");
     }
 }
 
 void removeMenuItem() {
     int id;
     bool found = false;
     int index;
     
     printf("Enter item ID to remove: ");
     scanf("%d", &id);
     
     for (index = 0; index < menuItemCount; index++) {
         if (menuItems[index].id == id) {
             found = true;
             break;
         }
     }
     
     if (!found) {
         printf("Item not found.\n");
         return;
     }
     
     // Shift all elements after the removed item
     for (int i = index; i < menuItemCount - 1; i++) {
         menuItems[i] = menuItems[i + 1];
     }
     
     menuItemCount--;
     printf("Menu item removed successfully!\n");
 }
 
 // Table Functions
 void initializeTables() {
     for (int i = 0; i < MAX_TABLES; i++) {
         tables[i].tableNumber = i + 1;
         tables[i].occupied = false;
         tables[i].customerCount = 0;
         tables[i].bill = 0.0;
     }
     tableCount = MAX_TABLES;
 }
 
 void displayTables() {
     printf("\n===== TABLES STATUS =====\n");
     printf("Table\tStatus\t\tCustomers\tBill\t\tTime\n");
     printf("------------------------------------------------------------------\n");
     
     for (int i = 0; i < tableCount; i++) {
         char timeStr[30] = "N/A";
         
         if (tables[i].occupied) {
             struct tm *timeinfo;
             timeinfo = localtime(&tables[i].occupiedSince);
             strftime(timeStr, sizeof(timeStr), "%H:%M:%S", timeinfo);
         }
         
         printf("%d\t%-10s\t%d\t\t$%.2f\t\t%s\n", 
                tables[i].tableNumber, 
                tables[i].occupied ? "Occupied" : "Free", 
                tables[i].customerCount,
                tables[i].bill,
                timeStr);
     }
 }
 
 void occupyTable() {
     int tableNum, customers;
     bool found = false;
     
     displayTables();
     printf("\nEnter table number to occupy: ");
     scanf("%d", &tableNum);
     
     for (int i = 0; i < tableCount; i++) {
         if (tables[i].tableNumber == tableNum) {
             found = true;
             if (!tables[i].occupied) {
                 printf("Enter number of customers: ");
                 scanf("%d", &customers);
                 
                 tables[i].occupied = true;
                 tables[i].customerCount = customers;
                 tables[i].bill = 0.0;
                 tables[i].occupiedSince = time(NULL);
                 
                 printf("Table %d is now occupied.\n", tableNum);
             } else {
                 printf("Table is already occupied.\n");
             }
             break;
         }
     }
     
     if (!found) {
         printf("Table not found.\n");
     }
 }
 
 void printBill(int tableNum) {
     bool found = false;
     
     for (int i = 0; i < tableCount; i++) {
         if (tables[i].tableNumber == tableNum && tables[i].occupied) {
             found = true;
             
             // Calculate time spent
             time_t now = time(NULL);
             double timeSpent = difftime(now, tables[i].occupiedSince);
             int hours = (int)(timeSpent / 3600);
             int minutes = (int)((timeSpent - hours * 3600) / 60);
             
             printf("\n=======================================\n");
             printf("           RESTAURANT BILL             \n");
             printf("=======================================\n");
             printf("Table Number: %d\n", tableNum);
             printf("Number of Guests: %d\n", tables[i].customerCount);
             printf("Time Spent: %d hours, %d minutes\n", hours, minutes);
             printf("---------------------------------------\n");
             printf("Total Amount: $%.2f\n", tables[i].bill);
             printf("---------------------------------------\n");
             printf("Thank you for dining with us!\n");
             printf("=======================================\n");
             
             break;
         }
     }
     
     if (!found) {
         printf("Table not found or not occupied.\n");
     }
 }
 
 void releaseTable() {
     int tableNum;
     bool found = false;
     char choice;
     
     displayTables();
     printf("\nEnter table number to release: ");
     scanf("%d", &tableNum);
     
     for (int i = 0; i < tableCount; i++) {
         if (tables[i].tableNumber == tableNum) {
             found = true;
             if (tables[i].occupied) {
                 // Print bill first
                 printBill(tableNum);
                 
                 printf("\nConfirm table release? (y/n): ");
                 scanf(" %c", &choice);
                 
                 if (choice == 'y' || choice == 'Y') {
                     tables[i].occupied = false;
                     tables[i].customerCount = 0;
                     tables[i].bill = 0.0;
                     printf("Table %d has been released.\n", tableNum);
                 } else {
                     printf("Table release canceled.\n");
                 }
             } else {
                 printf("Table is already free.\n");
             }
             break;
         }
     }
     
     if (!found) {
         printf("Table not found.\n");
     }
 }
 
 // Order Queue Functions
 bool isQueueEmpty() {
     return (queueFront == -1);
 }
 
 bool isQueueFull() {
     return ((queueRear + 1) % MAX_ORDERS == queueFront);
 }
 
 void enqueueOrder(Order order) {
     if (isQueueFull()) {
         printf("Order queue is full. Cannot add more orders.\n");
         return;
     }
     
     if (isQueueEmpty()) {
         queueFront = queueRear = 0;
     } else {
         queueRear = (queueRear + 1) % MAX_ORDERS;
     }
     
     orderQueue[queueRear] = order;
 }
 
 Order dequeueOrder() {
     Order emptyOrder = {0};
     
     if (isQueueEmpty()) {
         printf("Order queue is empty.\n");
         return emptyOrder;
     }
     
     Order order = orderQueue[queueFront];
     
     if (queueFront == queueRear) {
         queueFront = queueRear = -1;
     } else {
         queueFront = (queueFront + 1) % MAX_ORDERS;
     }
     
     return order;
 }
 
 void displayOrderQueue() {
     if (isQueueEmpty()) {
         printf("Order queue is empty.\n");
         return;
     }
     
     printf("\n===== PENDING ORDERS =====\n");
     printf("Order ID\tTable\tItem ID\tQuantity\tTime\n");
     printf("-------------------------------------------------------\n");
     
     int i = queueFront;
     do {
         char timeStr[30];
         struct tm *timeinfo = localtime(&orderQueue[i].orderTime);
         strftime(timeStr, sizeof(timeStr), "%H:%M:%S", timeinfo);
         
         printf("%d\t\t%d\t%d\t%d\t\t%s\n", 
                orderQueue[i].orderId,
                orderQueue[i].tableNumber,
                orderQueue[i].itemId,
                orderQueue[i].quantity,
                timeStr);
         
         i = (i + 1) % MAX_ORDERS;
     } while (i != (queueRear + 1) % MAX_ORDERS);
 }
 
 void placeOrder() {
     int tableNum, itemId, quantity;
     static int orderIdCounter = 1000;
     bool tableFound = false;
     bool itemFound = false;
     int tableIndex = -1;
     char placeAnother = 'y';
     
     displayTables();
     printf("\nEnter table number: ");
     scanf("%d", &tableNum);
     
     // Find table
     for (int i = 0; i < tableCount; i++) {
         if (tables[i].tableNumber == tableNum) {
             tableFound = true;
             tableIndex = i;
             
             if (!tables[i].occupied) {
                 printf("Table is not occupied. Please occupy the table first.\n");
                 return;
             }
             break;
         }
     }
     
     if (!tableFound) {
         printf("Table not found.\n");
         return;
     }
     
     // Keep placing orders until user is done
     while (placeAnother == 'y' || placeAnother == 'Y') {
         displayMenu();
         printf("\nEnter item ID: ");
         scanf("%d", &itemId);
         
         // Find item
         itemFound = false;
         for (int i = 0; i < menuItemCount; i++) {
             if (menuItems[i].id == itemId) {
                 itemFound = true;
                 
                 if (!menuItems[i].available) {
                     printf("Item is not available.\n");
                     break;
                 }
                 
                 printf("Enter quantity: ");
                 scanf("%d", &quantity);
                 
                 // Update inventory
                 InventoryNode* item = findInventoryItem(inventoryRoot, itemId);
                 if (item && item->quantity >= quantity) {
                     updateInventory(itemId, -quantity);
                 } else {
                     printf("Not enough inventory for this item.\n");
                     break;
                 }
                 
                 // Update table bill
                 tables[tableIndex].bill += menuItems[i].price * quantity;
                 
                 // Create and enqueue order
                 Order newOrder;
                 newOrder.orderId = orderIdCounter++;
                 newOrder.tableNumber = tableNum;
                 newOrder.itemId = itemId;
                 newOrder.quantity = quantity;
                 newOrder.isCompleted = false;
                 newOrder.orderTime = time(NULL);
                 
                 enqueueOrder(newOrder);
                 printf("Order placed successfully! Order ID: %d\n", newOrder.orderId);
                 break;
             }
         }
         
         if (!itemFound) {
             printf("Item not found.\n");
         }
         
         printf("\nPlace another order for this table? (y/n): ");
         scanf(" %c", &placeAnother);
     }
 }
 
 void processOrder() {
     if (isQueueEmpty()) {
         printf("No orders to process.\n");
         return;
     }
     
     displayOrderQueue();
     int orderId;
     bool found = false;
     Order currentOrder;
     
     printf("\nEnter order ID to process (or 0 to process the oldest order): ");
     scanf("%d", &orderId);
     
     if (orderId == 0) {
         // Process the oldest order (front of queue)
         Order order = dequeueOrder();
         order.isCompleted = true;
         
         // Add to order history stack
         pushToHistory(order);
         
         printf("Order %d has been processed and completed.\n", order.orderId);
     } else {
         // Process specific order
         // Create temporary queue to hold unprocessed orders
         Order tempQueue[MAX_ORDERS];
         int tempFront = -1;
         int tempRear = -1;
         
         while (!isQueueEmpty()) {
             currentOrder = dequeueOrder();
             
             if (currentOrder.orderId == orderId) {
                 found = true;
                 currentOrder.isCompleted = true;
                 pushToHistory(currentOrder);
                 printf("Order %d has been processed and completed.\n", currentOrder.orderId);
             } else {
                 // Add to temporary queue
                 if (tempFront == -1) {
                     tempFront = tempRear = 0;
                 } else {
                     tempRear = (tempRear + 1) % MAX_ORDERS;
                 }
                 tempQueue[tempRear] = currentOrder;
             }
         }
         
         // Restore unprocessed orders back to the main queue
         for (int i = tempFront; i != -1 && tempFront != -1; i = (i + 1) % MAX_ORDERS) {
             enqueueOrder(tempQueue[i]);
             if (i == tempRear) break;
         }
         
         if (!found) {
             printf("Order ID %d not found in the queue.\n", orderId);
         }
     }
 }
 
 // Order History Stack Functions
 bool isStackEmpty() {
     return (historyTop == -1);
 }
 
 bool isStackFull() {
     return (historyTop == MAX_ORDERS - 1);
 }
 
 void pushToHistory(Order order) {
     if (isStackFull()) {
         printf("Order history is full. Cannot add more orders.\n");
         return;
     }
     
     orderHistory[++historyTop] = order;
 }
 
 Order popFromHistory() {
     Order emptyOrder = {0};
     
     if (isStackEmpty()) {
         printf("Order history is empty.\n");
         return emptyOrder;
     }
     
     return orderHistory[historyTop--];
 }
 
 void displayOrderHistory() {
     if (isStackEmpty()) {
         printf("Order history is empty.\n");
         return;
     }
     
     printf("\n===== ORDER HISTORY (Most recent first) =====\n");
     printf("Order ID\tTable\tItem ID\tQuantity\tTime\n");
     printf("-------------------------------------------------------\n");
     
     for (int i = historyTop; i >= 0; i--) {
         char timeStr[30];
         struct tm *timeinfo = localtime(&orderHistory[i].orderTime);
         strftime(timeStr, sizeof(timeStr), "%H:%M:%S", timeinfo);
         
         printf("%d\t\t%d\t%d\t%d\t\t%s\n", 
                orderHistory[i].orderId,
                orderHistory[i].tableNumber,
                orderHistory[i].itemId,
                orderHistory[i].quantity,
                timeStr);
     }
 }
 
 // Waiting List Linked List Functions
 void addToWaitingList() {
     CustomerNode* newCustomer = (CustomerNode*)malloc(sizeof(CustomerNode));
     if (newCustomer == NULL) {
         printf("Memory allocation failed.\n");
         return;
     }
     
     static int customerId = 1;
     newCustomer->id = customerId++;
     
     printf("Enter customer name: ");
     scanf(" %[^\n]", newCustomer->name);
     
     printf("Enter party size: ");
     scanf("%d", &newCustomer->partySize);
     
     printf("Enter phone number: ");
     scanf(" %[^\n]", newCustomer->phoneNumber);
     
     newCustomer->arrivalTime = time(NULL);
     newCustomer->next = NULL;
     
     // Add to end of list
     if (waitingListHead == NULL) {
         waitingListHead = newCustomer;
     } else {
         CustomerNode* current = waitingListHead;
         while (current->next != NULL) {
             current = current->next;
         }
         current->next = newCustomer;
     }
     
     printf("Customer added to waiting list. ID: %d\n", newCustomer->id);
 }
 
 void removeFromWaitingList() {
     if (waitingListHead == NULL) {
         printf("Waiting list is empty.\n");
         return;
     }
     
     int choice;
     printf("1. Remove first customer\n");
     printf("2. Remove by ID\n");
     printf("Enter choice: ");
     scanf("%d", &choice);
     
     if (choice == 1) {
         CustomerNode* temp = waitingListHead;
         waitingListHead = waitingListHead->next;
         printf("Removed customer: %s (ID: %d)\n", temp->name, temp->id);
         free(temp);
     } else if (choice == 2) {
         int id;
         printf("Enter customer ID to remove: ");
         scanf("%d", &id);
         
         if (waitingListHead->id == id) {
             CustomerNode* temp = waitingListHead;
             waitingListHead = waitingListHead->next;
             printf("Removed customer: %s (ID: %d)\n", temp->name, temp->id);
             free(temp);
             return;
         }
         
         CustomerNode* current = waitingListHead;
         CustomerNode* prev = NULL;
         bool found = false;
         
         while (current != NULL) {
             if (current->id == id) {
                 found = true;
                 break;
             }
             prev = current;
             current = current->next;
         }
         
         if (found) {
             prev->next = current->next;
             printf("Removed customer: %s (ID: %d)\n", current->name, current->id);
             free(current);
         } else {
             printf("Customer with ID %d not found.\n", id);
         }
     }
 }
 
 void displayWaitingList() {
     if (waitingListHead == NULL) {
         printf("Waiting list is empty.\n");
         return;
     }
     
     printf("\n===== WAITING LIST =====\n");
     printf("ID\tName\t\tParty Size\tPhone\t\tWaiting Since\n");
     printf("--------------------------------------------------------------------\n");
     
     CustomerNode* current = waitingListHead;
     while (current != NULL) {
         char timeStr[30];
         struct tm *timeinfo = localtime(&current->arrivalTime);
         strftime(timeStr, sizeof(timeStr), "%H:%M:%S", timeinfo);
         
         printf("%d\t%-15s\t%d\t\t%-15s\t%s\n", 
                current->id,
                current->name,
                current->partySize,
                current->phoneNumber,
                timeStr);
         
         current = current->next;
     }
 }
 
 // Inventory BST Functions
 InventoryNode* createInventoryNode(int id, char* name, int quantity) {
     InventoryNode* newNode = (InventoryNode*)malloc(sizeof(InventoryNode));
     if (newNode == NULL) {
         printf("Memory allocation failed.\n");
         return NULL;
     }
     
     newNode->itemId = id;
     strcpy(newNode->itemName, name);
     newNode->quantity = quantity;
     newNode->left = NULL;
     newNode->right = NULL;
     
     return newNode;
 }
 
 InventoryNode* insertInventory(InventoryNode* root, int id, char* name, int quantity) {
     if (root == NULL) {
         return createInventoryNode(id, name, quantity);
     }
     
     if (id < root->itemId) {
         root->left = insertInventory(root->left, id, name, quantity);
     } else if (id > root->itemId) {
         root->right = insertInventory(root->right, id, name, quantity);
     } else {
         // Item already exists, update quantity
         root->quantity += quantity;
     }
     
     return root;
 }
 
 InventoryNode* findInventoryItem(InventoryNode* root, int id) {
     if (root == NULL || root->itemId == id) {
         return root;
     }
     
     if (id < root->itemId) {
         return findInventoryItem(root->left, id);
     } else {
         return findInventoryItem(root->right, id);
     }
 }
 
 void updateInventory(int itemId, int quantityChange) {
     InventoryNode* item = findInventoryItem(inventoryRoot, itemId);
     
     if (item == NULL) {
         printf("Item with ID %d not found in inventory.\n", itemId);
         return;
     }
     
     if (item->quantity + quantityChange < 0) {
         printf("Not enough inventory for this item.\n");
         return;
     }
     
     item->quantity += quantityChange;
     printf("Inventory updated. Item ID: %d, New quantity: %d\n", itemId, item->quantity);
 }
 
 void displayInventory(InventoryNode* root) {
     static bool isFirstCall = true;
     
     if (isFirstCall) {
         printf("\n===== INVENTORY =====\n");
         printf("ID\tName\t\tQuantity\n");
         printf("--------------------------------\n");
         isFirstCall = false;
     }
     
     if (root != NULL) {
         displayInventory(root->left);
         printf("%d\t%-15s\t%d\n", root->itemId, root->itemName, root->quantity);
         displayInventory(root->right);
     }
     
     if (root == inventoryRoot) {
         isFirstCall = true;
     }
 }
 
 void initializeInventory() {
     // Initialize inventory with menu items
     for (int i = 0; i < menuItemCount; i++) {
         inventoryRoot = insertInventory(inventoryRoot, menuItems[i].id, menuItems[i].name, 20);
     }
 }
 
 void freeInventoryTree(InventoryNode* root) {
     if (root != NULL) {
         freeInventoryTree(root->left);
         freeInventoryTree(root->right);
         free(root);
     }
 }
 
 void manageInventory() {
     int choice, id, quantity;
     char name[MAX_NAME];
     
     do {
         printf("\n===== INVENTORY MANAGEMENT =====\n");
         printf("1. Display Inventory\n");
         printf("2. Add New Item\n");
         printf("3. Update Quantity\n");
         printf("4. Return to Main Menu\n");
         printf("Enter choice: ");
         scanf("%d", &choice);
         
         switch (choice) {
             case 1:
                 displayInventory(inventoryRoot);
                 break;
             case 2:
                 printf("Enter item ID: ");
                 scanf("%d", &id);
                 printf("Enter item name: ");
                 scanf(" %[^\n]", name);
                 printf("Enter quantity: ");
                 scanf("%d", &quantity);
                 inventoryRoot = insertInventory(inventoryRoot, id, name, quantity);
                 printf("Item added to inventory.\n");
                 break;
             case 3:
                 printf("Enter item ID: ");
                 scanf("%d", &id);
                 printf("Enter quantity change (positive to add, negative to remove): ");
                 scanf("%d", &quantity);
                 updateInventory(id, quantity);
                 break;
             case 4:
                 printf("Returning to main menu...\n");
                 break;
             default:
                 printf("Invalid choice.\n");
         }
     } while (choice != 4);
 }
 
 // Main Menu Function
 void displayMainMenu() {
     printf("\n============================\n");
     printf("   RESTAURANT MANAGEMENT SYSTEM\n");
     printf("============================\n");
     printf("1. Menu Management\n");
     printf("2. Table Management\n");
     printf("3. Order Management\n");
     printf("4. Waiting List Management\n");
     printf("5. Inventory Management\n");
     printf("6. Exit\n");
     printf("Enter your choice: ");
 }
 
 void menuManagement() {
     int choice;
     
     do {
         printf("\n===== MENU MANAGEMENT =====\n");
         printf("1. Display Menu\n");
         printf("2. Add Menu Item\n");
         printf("3. Update Menu Item\n");
         printf("4. Remove Menu Item\n");
         printf("5. Return to Main Menu\n");
         printf("Enter choice: ");
         scanf("%d", &choice);
         
         switch (choice) {
             case 1:
                 displayMenu();
                 break;
             case 2:
                 addMenuItem();
                 break;
             case 3:
                 updateMenuItem();
                 break;
             case 4:
                 removeMenuItem();
                 break;
             case 5:
                 printf("Returning to main menu...\n");
                 break;
             default:
                 printf("Invalid choice. Please try again.\n");
         }
     } while (choice != 5);
 }
 
 void tableManagement() {
     int choice;
     
     do {
         printf("\n===== TABLE MANAGEMENT =====\n");
         printf("1. Display Tables\n");
         printf("2. Occupy Table\n");
         printf("3. Release Table\n");
         printf("4. Return to Main Menu\n");
         printf("Enter choice: ");
         scanf("%d", &choice);
         
         switch (choice) {
             case 1:
                 displayTables();
                 break;
             case 2:
                 occupyTable();
                 break;
             case 3:
                 releaseTable();
                 break;
             case 4:
                 printf("Returning to main menu...\n");
                 break;
             default:
                 printf("Invalid choice. Please try again.\n");
         }
     } while (choice != 4);
 }
 
 void orderManagement() {
     int choice;
     
     do {
         printf("\n===== ORDER MANAGEMENT =====\n");
         printf("1. Place Order\n");
         printf("2. Process Order\n");
         printf("3. Display Order Queue\n");
         printf("4. Display Order History\n");
         printf("5. Return to Main Menu\n");
         printf("Enter choice: ");
         scanf("%d", &choice);
         
         switch (choice) {
             case 1:
                 placeOrder();
                 break;
             case 2:
                 processOrder();
                 break;
             case 3:
                 displayOrderQueue();
                 break;
             case 4:
                 displayOrderHistory();
                 break;
             case 5:
                 printf("Returning to main menu...\n");
                 break;
             default:
                 printf("Invalid choice. Please try again.\n");
         }
     } while (choice != 5);
 }
 
 void waitingListManagement() {
     int choice;
     
     do {
         printf("\n===== WAITING LIST MANAGEMENT =====\n");
         printf("1. Add Customer to Waiting List\n");
         printf("2. Remove Customer from Waiting List\n");
         printf("3. Display Waiting List\n");
         printf("4. Return to Main Menu\n");
         printf("Enter choice: ");
         scanf("%d", &choice);
         
         switch (choice) {
             case 1:
                 addToWaitingList();
                 break;
             case 2:
                 removeFromWaitingList();
                 break;
             case 3:
                 displayWaitingList();
                 break;
             case 4:
                 printf("Returning to main menu...\n");
                 break;
             default:
                 printf("Invalid choice. Please try again.\n");
         }
     } while (choice != 4);
 }
 
 // Main Function
 int main() {
     int choice;
     
     // Initialize data
     initializeMenu();
     initializeTables();
     initializeInventory();
     
     printf("Welcome to Restaurant Management System!\n");
     
     do {
         displayMainMenu();
         scanf("%d", &choice);
         
         switch (choice) {
             case 1:
                 menuManagement();
                 break;
             case 2:
                 tableManagement();
                 break;
             case 3:
                 orderManagement();
                 break;
             case 4:
                 waitingListManagement();
                 break;
             case 5:
                 manageInventory();
                 break;
             case 6:
                 printf("Thank you for using Restaurant Management System. Goodbye!\n");
                 break;
             default:
                 printf("Invalid choice. Please try again.\n");
         }
     } while (choice != 6);
     
     // Free memory allocated for linked list and BST
     // Free waiting list
     CustomerNode* current = waitingListHead;
     CustomerNode* next;
     while (current != NULL) {
         next = current->next;
         free(current);
         current = next;
     }
     
     // Free BST (using post-order traversal)
     freeInventoryTree(inventoryRoot);
     
     return 0;
 }