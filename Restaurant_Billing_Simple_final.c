#include <stdio.h>  // For input-output functions like printf, scanf
#include <string.h> // For string operations
#include <time.h>   // For real-time date and time

// Union to store quantity or discount (memory-efficient)
typedef union
{
    int quantity;   // Stores quantity ordered
    float discount; // Stores discount percentage
} OrderInfo;

// Structure to store menu item details
typedef struct
{
    int id;          // Item ID
    char name[20];   // Item name
    float basePrice; // Original price of item
} Menu;

// Nested structure to store full order details
typedef struct
{
    Menu item;        // Menu item selected
    OrderInfo info;   // Quantity / discount (union)
    char cuisine[20]; // Cuisine type
    char quality[20]; // Quality (Normal / Premium)
    int extraPatty;   // Extra patty for burger
    int extraInch;    // Extra size for pizza
} Order;

int main()
{

    // Declare and initialize menu items
    Menu menu[3] = {
        {1, "Burger", 200},
        {2, "Pizza", 500},
        {3, "Coffee", 120}};

    Order order;              // Declare order variable
    int choice;               // Store menu choice
    float price = 0;          // Final calculated price
    float vat = 0;            // VAT amount
    float discountAmount = 0; // Discount amount

    // Get current time
    time_t t = time(NULL);         // Get system time
    struct tm tm = *localtime(&t); // Convert to local time

    // Greeting based on time
    if (tm.tm_hour < 12)
        printf("\nGood Morning ☀️\n");
    else if (tm.tm_hour < 16)
        printf("\nGood Afternoon 🌤️\n");
    else if (tm.tm_hour < 20)
        printf("\nGood Evening 🌆\n");
    else
        printf("\nGood Night 🌙\n");

    // Display menu
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < 3; i++)
    {
        printf("%d. %s - %.2f Tk\n", menu[i].id, menu[i].name, menu[i].basePrice);
    }

    // Take menu choice
    printf("\nSelect item by ID: ");
    scanf("%d", &choice);

    // Assign selected menu item
    order.item = menu[choice - 1];

    // Take quantity
    printf("Enter quantity: ");
    scanf("%d", &order.info.quantity);

    // Take quality
    printf("Enter quality (Normal/Premium): ");
    scanf("%s", order.quality);

    // Take cuisine
    printf("Enter cuisine (Local/Italian/Chinese): ");
    scanf("%s", order.cuisine);

    // Set base price
    price = order.item.basePrice;

    // Burger extra patty logic
    if (strcmp(order.item.name, "Burger") == 0)
    {
        printf("Enter number of extra patties: ");
        scanf("%d", &order.extraPatty);
        price += order.extraPatty * (0.10 * order.item.basePrice);
    }

    // Pizza size increase logic
    if (strcmp(order.item.name, "Pizza") == 0)
    {
        printf("Enter extra size in inches (multiple of 2): ");
        scanf("%d", &order.extraInch);
        price += (order.extraInch / 2) * (0.10 * order.item.basePrice);
    }

    // Multiply price by quantity
    price *= order.info.quantity;

    // Discount calculation
    if (order.info.quantity >= 10)
        order.info.discount = 25;
    else if (order.info.quantity >= 5)
        order.info.discount = 15;
    else
        order.info.discount = 0;

    // Apply discount
    discountAmount = (order.info.discount / 100) * price;
    price -= discountAmount;

    // VAT calculation (10% of original price)
    vat = 0.10 * price;
    price += vat;

    // Print receipt
    printf("\n--- Receipt ---\n");
    printf("Item      : %s\n", order.item.name);
    printf("Cuisine   : %s\n", order.cuisine);
    printf("Quality   : %s\n", order.quality);
    printf("Quantity  : %d\n", order.info.quantity);
    printf("Discount  : %.0f%%\n", order.info.discount);
    printf("VAT       : %.2f Tk\n", vat);
    printf("Total Bill: %.2f Tk\n", price);
    printf("Time      : %02d:%02d\n", tm.tm_hour, tm.tm_min);

    // Outro greeting
    printf("\nCome again please 😊\n");

    return 0; // End of program
}