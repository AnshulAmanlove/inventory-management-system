#include<stdio.h>
#define maxItems 100

typedef struct {
    int id;
    int quantity;
    float price;
} Item;

void loadFile(Item inventory[], int *count);
void addItem(Item inventory[],int *count);
void removeItem(Item inventory[],int *count);
void saveFile(Item inventory[], int count);
void viewInventory(const Item inventory[], int count);
void findItem(Item inventory[],int *count);
void changePrice(Item inventory[],int *count);
void changeQuantity(Item inventory[],int *count);
//////////////////////////////////////////////////////////////////////////////
int main(){
    Item inventory[maxItems];
    int count = 0;
    int x;
    loadFile(inventory,&count);

    do{
        printf("\n=== Inventory Management System ===\n");
        printf("1. Add New Item\n");
        printf("2. Remove Item\n");
        printf("3. Find Item\n");
        printf("4. View All Inventory\n");
        printf("5. Change Price\n");
        printf("6. Change Quantity\n");
        printf("7. Exit\n");
        printf("\nEnter your choice: ");

        scanf("%d",&x);

        if(x >= 1 && x <= 7 ){
        }
        else{
          printf("invalid input\n");
        }

        switch (x) {
            case 1:
                addItem(inventory, &count);
                break;
            case 2:
                removeItem(inventory,&count);
                break;
            case 3:
                findItem(inventory,&count);
                break;
            case 4:
                viewInventory(inventory, count);
                break;
            case 5:
                changePrice(inventory, &count);
                break;
            case 6:
                changeQuantity(inventory, &count);
                break;
            case 7:
                saveFile(inventory, count);
                printf("Data saved. Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
        
    } while (x != 7);

    return 0;
    
}

void addItem(Item inventory[],int *count){
    if(*count >= maxItems){
        printf("Inventory is full\n");
        return;
    }
    Item new_item;

    printf("enter id: ");
    scanf("%d",&new_item.id);

    for(int i = 0; i < *count; i++){
        if(inventory[i].id == new_item.id){
            printf("Error: Item already exists\n", new_item.id);
            return;
        }
    }

    printf("enter quantity: ");
    scanf("%d",&new_item.quantity);

    printf("enter price: ");
    scanf("%f",&new_item.price);

    inventory[*count] = new_item;
    (*count)++;
    saveFile(inventory,*count);
    printf("data stored in inventory");
}

void removeItem(Item inventory[], int *count){

    int id;
    printf("enter id to remove the item: ");
    scanf("%d",&id);

    int x = -1;

    for(int i = 0; i < *count; i++){
        if(inventory[i].id == id){
            x = i;
            break;
        }
    }
    if(x== -1){
        printf("\nitem not found");
        return;
    }

    for(int i = x; i < (*count)-1;i++){
        inventory[i] = inventory[i+1];
    }

    (*count)--;
    saveFile(inventory,*count);

}

void saveFile(Item inventory[], int count){
    FILE *pt = fopen("inventory","w");

    fprintf(pt,"%d\n",count);
    for(int i = 0; i<count; i++){
        fprintf(pt,"%d|%d|%.2f\n",inventory[i].id,inventory[i].quantity,inventory[i].price);
    }
    fclose(pt);
}

void loadFile(Item inventory[], int *count){
    FILE *pt = fopen("inventory","r");
    *count = 0;

    if(pt == NULL){
        return;
    }
    fscanf(pt, "%d\n", count);

    for(int i = 0; i < *count; i++){
        fscanf(pt, "%d|%d|%f",&inventory[i].id,&inventory[i].quantity,&inventory[i].price);
    }

    fclose(pt);
}

void viewInventory(const Item inventory[], int count) {
    if (count == 0) {
        printf("Inventory is currently empty.\n");
        return;
    }

    printf("\n%-10s %-12s %-12s\n", "ID", "Quantity", "Price");
    printf("------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-12d %-12.2f\n",inventory[i].id,inventory[i].quantity,inventory[i].price);
    }
    printf("\n");
}

void findItem(Item inventory[],int *count){

    int id;
    int b;
    printf("enter id: ");
    scanf("%d",&id);

    for(int i = 0; i < *count; i++){
        if(inventory[i].id == id){
            printf("\n%-10s %-12s %-12s\n", "ID", "Quantity", "Price");
            printf("------------------------------------\n");
            printf("%-10d %-12d %-12.2f\n",inventory[i].id,inventory[i].quantity,inventory[i].price);
            b=1;
            break;
        }
        else{
            b=0;
        }
    }
    if(b==0){
        printf("item does not exist");
    }

}
void changePrice(Item inventory[],int *count){

    int id;
    float price;
    int b; 
    printf("enter id: ");
    scanf("%d",&id);

    printf("enter new price: ");
    scanf("%f",&price);

    for(int i = 0; i < *count; i++){
        if(inventory[i].id == id){
            inventory[i].price = price;
            b = 1;
            break;
        }
        else{
            b=0;
        }
    }
    saveFile(inventory,*count);
    if(b==0){
        printf("item does not exist");
    }

}
void changeQuantity(Item inventory[],int *count){
    int id;
    int quantity;
    int b;
    printf("enter id: ");
    scanf("%d",&id);

    printf("enter new quantity: ");
    scanf("%d",&quantity);

    for(int i = 0; i < *count; i++){
        if(inventory[i].id == id){
            inventory[i].quantity = quantity;
            b=1;
            break;
        }
        else{
            b=0;
        }
    }
    saveFile(inventory,*count);
    if(b==0){
        printf("item does not exist");
    }

}
