#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 100
#define MAX_CART 20
#define LOW_STOCK 10

const float DISCOUNT = 0.05;    

struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
};

struct Customer {
    int id;
    char name[50];
    float totalSpent;
};

struct Product products[MAX_PRODUCTS];
struct Customer customers[MAX_CUSTOMERS];
int productCount = 0;
int customerCount = 0;
int billCount = 0;
char today[20];


void saveData()
{
    FILE *fp;
    int i;

    fp = fopen("products.txt", "w");
    if (fp == NULL) {
        printf("Error opening products file!\n");
        return;
    }
    for (i = 0; i < productCount; i++)
        fprintf(fp, "%d %.2f %d %s\n", products[i].id, products[i].price,
                products[i].quantity, products[i].name);
    fclose(fp);

    fp = fopen("customers.txt", "w");
    if (fp == NULL) {
        printf("Error opening customers file!\n");
        return;
    }
    for (i = 0; i < customerCount; i++)
        fprintf(fp, "%d %.2f %s\n", customers[i].id, customers[i].totalSpent,
                customers[i].name);
    fclose(fp);
}


void loadData()
{
    FILE *fp;
    char date[20];
    int bill, loyalty;
    float sub, disc, total;

    fp = fopen("products.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d %f %d %[^\n]", &products[productCount].id,
                      &products[productCount].price, &products[productCount].quantity,
                      products[productCount].name) == 4)
            productCount++;
        fclose(fp);
    }

    fp = fopen("customers.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d %f %[^\n]", &customers[customerCount].id,
                      &customers[customerCount].totalSpent,
                      customers[customerCount].name) == 3)
            customerCount++;
        fclose(fp);
    }

    fp = fopen("sales.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%19s %d %d %f %f %f", date, &bill, &loyalty, &sub, &disc, &total) == 6)
            billCount++;
        fclose(fp);
    }
}


int findProduct(int id)
{
    int i;
    for (i = 0; i < productCount; i++) {
        if (products[i].id == id)
            return i;
    }
    return -1;
}


void billing()
{
    int cartIndex[MAX_CART];
    int cartQty[MAX_CART];      
    int n = 0, i, j, id, qty, c = -1;
    float subtotal = 0, discount = 0, total;
    FILE *fp;

    printf("\n--- NEW BILL --- (enter 0 to finish)\n");
    while (n < MAX_CART) {
        printf("\nEnter Product ID: ");
        scanf("%d", &id);
        if (id == 0)
            break;

        i = findProduct(id);
        if (i == -1) {
            printf("Product not found!\n");
            continue;
        }
        printf("%s, Price: %.2f, In stock: %d\n", products[i].name,
               products[i].price, products[i].quantity);
        printf("Enter Quantity: ");
        scanf("%d", &qty);
        if (qty <= 0 || qty > products[i].quantity) {
            printf("Invalid quantity!\n");
            continue;
        }

        cartIndex[n] = i;
        cartQty[n] = qty;
        n++;
        products[i].quantity = products[i].quantity - qty;   
        subtotal = subtotal + products[i].price * qty;
        printf("Added to bill.\n");
    }

    if (n == MAX_CART)
        printf("Bill is full!\n");
    if (n == 0) {
        printf("Nothing purchased.\n");
        return;
    }

    printf("Enter Loyalty ID (0 if none): ");
    scanf("%d", &id);
    for (j = 0; j < customerCount; j++) {
        if (customers[j].id == id)
            c = j;
    }
    if (c != -1)
        discount = subtotal * (5 / 100);
    else if (id != 0)
        printf("Loyalty ID not found. No discount.\n");

    total = subtotal - discount;

    printf("\n=========== BILL RECEIPT ===========\n");
    printf("Bill No: %d\tDate: %s\n", billCount, today);
    if (c != -1)
        printf("Customer: %s\n", customers[c].name);
    printf("------------------------------------\n");
    printf("Item\t\tQty\tPrice\tAmount\n");
    for (j = 0; j < n; j++) {
        i = cartIndex[j];
        printf("%s\t\t%d\t%.2f\t%.2f\n", products[i].name, cartQty[j],
               products[i].price, products[i].price * cartQty[j]);
    }
    printf("------------------------------------\n");
    printf("Subtotal : %.2f\n", subtotal);
    printf("Discount : %.2f\n", discount);
    printf("Total    : %.2f\n", total);
    printf("====================================\n");
    billCount++;

    if (c != -1) {
        customers[c].totalSpent = customers[c].totalSpent + total;
        id = customers[c].id;
    } else {
        id = 0;
    }
    saveData();

    fp = fopen("sales.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%s %d %d %.2f %.2f %.2f\n", today, billCount, id, subtotal, discount, total);
        fclose(fp);
    }
}
int main()
{
    int choice, option, i, pos, id, extra, count;
    char sure;
    float newPrice;
    struct Product p;
    struct Product *ptr;      
    struct Customer c;


    FILE *fp;
    char date[20], wanted[20];
    int bill, loyalty, bills;
    float sub, disc, total, sales, discounts;

    loadData();

    printf("\n===== SUPERMARKET MANAGEMENT SYSTEM =====\n");
    printf("Enter today's date (DD-MM-YYYY): ");
    scanf("%s", today);

    count = 0;
    for (i = 0; i < productCount; i++) {
        if (products[i].quantity < LOW_STOCK)
            count++;
    }
    if (count > 0)
        printf("Warning: %d product(s) are low on stock!\n", count);

    do {
        printf("\n=========== MAIN MENU ===========\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("6. Low Stock Report\n");
        printf("7. Billing\n");
        printf("8. Register Loyalty Customer\n");
        printf("9. View Loyalty Customers\n");
        printf("10. Daily Sales Summary\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:   
            if (productCount == MAX_PRODUCTS) {
                printf("Store is full!\n");
                break;
            }
            printf("Enter Product ID: ");
            scanf("%d", &p.id);
            if (p.id <= 0 || findProduct(p.id) != -1) {
                printf("Invalid or already used ID!\n");
                break;
            }
            printf("Enter Product Name: ");
            scanf(" %[^\n]", p.name);     
            printf("Enter Price: ");
            scanf("%f", &p.price);
            printf("Enter Quantity: ");
            scanf("%d", &p.quantity);
            if (p.price < 0 || p.quantity < 0) {
                printf("Price and quantity cannot be negative!\n");
                break;
            }
            products[productCount] = p;
            productCount++;
            saveData();
            printf("Product added successfully!\n");
            break;

        case 2:    
            if (productCount == 0) {
                printf("No products found!\n");
                break;
            }
            printf("\nID\tName\t\tPrice\tQty\n");
            printf("------------------------------------\n");
            for (i = 0; i < productCount; i++) {
                printf("%d\t%s\t\t%.2f\t%d", products[i].id, products[i].name,
                       products[i].price, products[i].quantity);
                if (products[i].quantity < LOW_STOCK)
                    printf("  (LOW STOCK)");
                printf("\n");
            }
            printf("Total products: %d\n", productCount);
            break;

        case 3:     
            printf("Enter Product ID: ");
            scanf("%d", &id);
            i = findProduct(id);
            if (i == -1) {
                printf("Product not found!\n");
                break;
            }
            printf("ID: %d\n", products[i].id);
            printf("Name: %s\n", products[i].name);
            printf("Price: %.2f\n", products[i].price);
            printf("Quantity: %d\n", products[i].quantity);
            break;

        case 4: 
            printf("Enter Product ID: ");
            scanf("%d", &id);
            i = findProduct(id);
            if (i == -1) {
                printf("Product not found!\n");
                break;
            }
            ptr = &products[i];
            printf("Product: %s, Price: %.2f, Qty: %d\n", ptr->name, ptr->price, ptr->quantity);
            printf("1. Change Price\n2. Add Stock\nEnter choice: ");
            scanf("%d", &option);

            if (option == 1) {
                printf("Enter new price: ");
                scanf("%f", &newPrice);
                if (newPrice < 0) {
                    printf("Price cannot be negative!\n");
                    break;
                }
                ptr->price = newPrice;
            } else if (option == 2) {
                printf("Enter quantity to add: ");
                scanf("%d", &extra);
                if (extra <= 0) {
                    printf("Quantity must be positive!\n");
                    break;
                }
                ptr->quantity = ptr->quantity + extra;
            } else {
                printf("Invalid choice!\n");
                break;
            }
            saveData();
            printf("Product updated!\n");
            break;

        case 5:     
            printf("Enter Product ID: ");
            scanf("%d", &id);
            pos = findProduct(id);
            if (pos == -1) {
                printf("Product not found!\n");
                break;
            }
            printf("Are you sure to delete %s? (y/n): ", products[pos].name);
            scanf(" %c", &sure);
            if (sure != 'y' && sure != 'Y') {
                printf("Delete cancelled.\n");
                break;
            }
            for (i = pos; i < productCount - 1; i++) 
                products[i] = products[i + 1];
            productCount--;
            saveData();
            printf("Product deleted!\n");
            break;

        case 6:  
            count = 0;
            printf("\nProducts with less than %d quantity:\n", LOW_STOCK);
            for (i = 0; i < productCount; i++) {
                if (products[i].quantity < LOW_STOCK) {
                    printf("%d\t%s\t\tQty: %d\n", products[i].id, products[i].name,
                           products[i].quantity);
                    count++;
                }
            }
            if (count == 0)
                printf("Stock levels are fine.\n");
            break;

        case 7:    
            billing();
            break;

        case 8:   
            if (customerCount == MAX_CUSTOMERS) {
                printf("Customer list is full!\n");
                break;
            }
            c.id = 1001 + customerCount;
            c.totalSpent = 0;
            printf("Enter customer name: ");
            scanf(" %[^\n]", c.name);
            customers[customerCount] = c;
            customerCount++;
            saveData();
            printf("Customer registered! Loyalty ID: %d\n", c.id);
            break;

        case 9:    
            if (customerCount == 0) {
                printf("No customers yet!\n");
                break;
            }
            printf("\nID\tName\t\tTotal Spent\n");
            for (i = 0; i < customerCount; i++)
                printf("%d\t%s\t\t%.2f\n", customers[i].id, customers[i].name,
                       customers[i].totalSpent);
            break;

        case 10:  
            fp = fopen("sales.txt", "r");
            if (fp == NULL) {
                printf("No sales yet!\n");
                break;
            }
            printf("Enter date (DD-MM-YYYY): ");
            scanf("%s", wanted);
            bills = 0;
            sales = 0;
            discounts = 0;

            printf("\nBill\tLoyalty\tSubtotal\tDiscount\tTotal\n");
            while (fscanf(fp, "%19s %d %d %f %f %f", date, &bill, &loyalty, &sub, &disc, &total) == 6) {
                if (strcmp(date, wanted) == 0) {
                    printf("%d\t%d\t%.2f\t\t%.2f\t\t%.2f\n", bill, loyalty, sub, disc, total);
                    bills++;
                    sales = sales + total;
                    discounts = discounts + disc;
                }
            }
            fclose(fp);
            printf("Total Bills: %d\n", bills);
            printf("Total Discount: %.2f\n", discounts);
            printf("Total Sales: %.2f\n", sales);
            break;

        case 0:
            printf("Thank you!\n");
            break;

        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}