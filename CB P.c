#include <stdio.h>
#include <string.h>

#define MAX_PETS 100

typedef struct {
    int id;
    char name[31];
    char category[21];
    int age;
    char owner[31];
    int Checkup, Vaccine, Hotel, hotelDays, grooming, Training;
    float bill;
    int flag;
} Pet;

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} Goods;

/* ========== GLOBAL ========== */
Pet pets[MAX_PETS];
int petCount = 0;
int nextPetId = 1;

/* ========== PRICES ========== */
float checkup = 500, vaccine = 800, perdayhotel = 1000;
float haircut = 300, bath = 200;
float obedience = 600, agility = 800, tricks = 700;

/* ========== UTILITY ========== */
void remove_newline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

/* ========== BILL ========== */
float calculate_bill(Pet *p) {
    float total = 0;
    if (p->Hotel) total += p->hotelDays * perdayhotel;
    if (p->Checkup) total += checkup;
    if (p->Vaccine) total += vaccine;
    if (p->grooming == 1) total += haircut;
    else if (p->grooming == 2) total += bath;
    else if (p->grooming == 3) total += haircut + bath;
    if (p->Training == 1) total += obedience;
    else if (p->Training == 2) total += agility;
    else if (p->Training == 3) total += tricks;
    return total;
}

/* ========== SERVICES ========== */
void Service(Pet *p) {
    int op;
    while (1) {
        printf("\n1.Hotel 2.Grooming 3.Medical 4.Training 0.Done\nChoose: ");
        scanf("%d", &op);
        if (op == 1) {
            printf("Hotel service? (1/0): ");
            scanf("%d", &p->Hotel);
            if (p->Hotel) {
                printf("Days: ");
                scanf("%d", &p->hotelDays);
            }
        } else if (op == 2) {
            printf("Grooming (0=None 1=Haircut 2=Bath 3=Both): ");
            scanf("%d", &p->grooming);
        } else if (op == 3) {
            printf("Checkup? (1/0): ");
            scanf("%d", &p->Checkup);
            printf("Vaccine? (1/0): ");
            scanf("%d", &p->Vaccine);
        } else if (op == 4) {
            printf("Training (0=None 1=Obedience 2=Agility 3=Tricks): ");
            scanf("%d", &p->Training);
        } else break;
    }
}

/* ========== PET FUNCTIONS ========== */
void AddPet() {
    Pet p = {0};
    p.id = nextPetId++;
    p.flag = 1;

    getchar();
    printf("Pet Name: ");
    fgets(p.name, 30, stdin); remove_newline(p.name);
    printf("Category: ");
    fgets(p.category, 20, stdin); remove_newline(p.category);
    printf("Age: ");
    scanf("%d", &p.age); getchar();
    printf("Owner Name: ");
    fgets(p.owner, 30, stdin); remove_newline(p.owner);

    Service(&p);
    p.bill = calculate_bill(&p);
    pets[petCount++] = p;

    printf("Pet added successfully! Bill = %.2f tk\n", p.bill);
}

void DisplayPets() {
    if (petCount == 0) {
        printf("No pets found.\n");
        return;
    }
    for (int i = 0; i < petCount; i++) {
        if (pets[i].flag) {
            printf("ID:%d Name:%s Category:%s Age:%d Owner:%s Bill:%.2f\n",
                   pets[i].id, pets[i].name, pets[i].category,
                   pets[i].age, pets[i].owner, pets[i].bill);
        }
    }
}

void SearchPet() {
    int id;
    printf("Enter Pet ID: ");
    scanf("%d", &id);
    for (int i = 0; i < petCount; i++) {
        if (pets[i].id == id && pets[i].flag) {
            printf("Found -> %s (%s)\n", pets[i].name, pets[i].owner);
            return;
        }
    }
    printf("Pet not found!\n");
}

void DeletePet() {
    int id;
    printf("Enter Pet ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < petCount; i++) {
        if (pets[i].id == id && pets[i].flag) {
            pets[i].flag = 0;
            printf("Pet deleted successfully!\n");
            return;
        }
    }
    printf("Pet not found!\n");
}

void UpdatePet() {
    int id;
    printf("Enter Pet ID to update: ");
    scanf("%d", &id);
    getchar();
    for (int i = 0; i < petCount; i++) {
        if (pets[i].id == id && pets[i].flag) {
            printf("New Name: ");
            fgets(pets[i].name, 30, stdin); remove_newline(pets[i].name);
            printf("New Owner: ");
            fgets(pets[i].owner, 30, stdin); remove_newline(pets[i].owner);
            Service(&pets[i]);
            pets[i].bill = calculate_bill(&pets[i]);
            printf("Pet updated successfully!\n");
            return;
        }
    }
    printf("Pet not found!\n");
}

/* ========== GOODS ========== */
void ViewStock() {
    FILE *fp = fopen("goods.txt", "r");
    if (!fp) {
        printf("No goods available.\n");
        return;
    }
    int id, qty;
    float price;
    char name[50];
    printf("\n--- AVAILABLE GOODS ---\n");
    while (fscanf(fp, "%d|%49[^|]|%f|%d\n",
                  &id, name, &price, &qty) == 4) {
        printf("ID:%d Name:%s Price:%.2f Qty:%d\n", id, name, price, qty);
    }
    fclose(fp);
}

void BuyGoods() {
    FILE *fp = fopen("goods.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp) {
        printf("Goods file not available!\n");
        return;
    }

    int id, qty, found = 0;
    float total = 0;
    Goods g;

    ViewStock();

    printf("\nEnter Goods ID: ");
    scanf("%d", &id);
    printf("Enter Quantity: ");
    scanf("%d", &qty);

    while (fscanf(fp, "%d|%49[^|]|%f|%d\n",
                  &g.id, g.name, &g.price, &g.quantity) == 4) {
        if (g.id == id && g.quantity >= qty) {
            g.quantity -= qty;
            total = g.price * qty;
            found = 1;
        }
        fprintf(temp, "%d|%s|%.2f|%d\n",
                g.id, g.name, g.price, g.quantity);
    }

    fclose(fp);
    fclose(temp);
    remove("goods.txt");
    rename("temp.txt", "goods.txt");

    if (found)
        printf("Purchase successful! Total bill = %.2f tk\n", total);
    else
        printf("Purchase failed! (Invalid ID or insufficient stock)\n");
}

/* ========== ADOPTION ========== */
void AddAdoptPet() {
    FILE *fp = fopen("adopt.txt", "a");
    if (!fp) return;
    Pet p;
    getchar();
    printf("Pet Name: ");
    fgets(p.name, 30, stdin); remove_newline(p.name);
    printf("Category: ");
    fgets(p.category, 20, stdin); remove_newline(p.category);
    printf("Age: ");
    scanf("%d", &p.age); getchar();
    printf("Owner Name: ");
    fgets(p.owner, 30, stdin); remove_newline(p.owner);

    fprintf(fp, "%d|%s|%s|%d|%s\n",
            nextPetId++, p.name, p.category, p.age, p.owner);
    fclose(fp);
    printf("Pet added for adoption!\n");
}

void ViewAdoptPet() {
    FILE *fp = fopen("adopt.txt", "r");
    if (!fp) {
        printf("No adoption pets.\n");
        return;
    }
    int id, age;
    char n[30], c[20], o[30];
    printf("\n--- ADOPTION LIST ---\n");
    while (fscanf(fp, "%d|%[^|]|%[^|]|%d|%[^\n]\n",
                  &id, n, c, &age, o) == 5) {
        printf("ID:%d Name:%s Category:%s Age:%d Owner:%s\n",
               id, n, c, age, o);
    }
    fclose(fp);
}

void AdoptPet() {
    FILE *fp = fopen("adopt.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp) return;

    int id, pid, age, found = 0;
    char n[30], c[20], o[30];
    printf("Enter Pet ID to adopt: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%d|%[^\n]\n",
                  &pid, n, c, &age, o) == 5) {
        if (pid == id) {
            found = 1;
            continue;
        }
        fprintf(temp, "%d|%s|%s|%d|%s\n", pid, n, c, age, o);
    }

    fclose(fp);
    fclose(temp);
    remove("adopt.txt");
    rename("temp.txt", "adopt.txt");

    if (found) printf("Pet adopted successfully!\n");
    else printf("Pet not found!\n");
}

/* ========== MAIN ========== */
int main() {
    int ch;
    while (1) {
        printf("\n===== PET CARE MANAGEMENT SYSTEM =====\n");
        printf("1. Add Pet\n");
        printf("2. Display Pets\n");
        printf("3. Buy Goods\n");
        printf("4. Search Pet\n");
        printf("5. Delete Pet\n");
        printf("6. Update Pet\n");
        printf("7. Add Adopt Pet\n");
        printf("8. View Adopt Pets\n");
        printf("9. Adopt Pet\n");
        printf("0. Exit\n");
        printf("Choose: ");

        scanf("%d", &ch);

        if (ch == 1) AddPet();
        else if (ch == 2) DisplayPets();
        else if (ch == 3) BuyGoods();
        else if (ch == 4) SearchPet();
        else if (ch == 5) DeletePet();
        else if (ch == 6) UpdatePet();
        else if (ch == 7) AddAdoptPet();
        else if (ch == 8) ViewAdoptPet();
        else if (ch == 9) AdoptPet();
        else if (ch == 0) break;
    }
    return 0;
}
