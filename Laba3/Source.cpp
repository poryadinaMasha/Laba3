#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

struct Country {
    char name[50];
    char importGoods[100];
    char exportGoods[100];
};

// Vvod informacii
void input(struct Country* c) {
    printf("Nazvanie strany: ");
    scanf(" %49[^\n]", c->name);

    printf("Import: ");
    scanf(" %99[^\n]", c->importGoods);

    printf("Eksport: ");
    scanf(" %99[^\n]", c->exportGoods);
}

// Vyvod informacii
void print(struct Country c) {
    printf("Strana: %s\n", c.name);
    printf("Import: %s\n", c.importGoods);
    printf("Eksport: %s\n", c.exportGoods);
}

// Sohranenie v fail
void save(struct Country a[], int n) {
    FILE* f = fopen("base.dat", "wb");

    if (f != NULL) {
        int count = fwrite(a, sizeof(struct Country), n, f);
        int result = fclose(f);

        if (count == n && result == 0)
            printf("Sohraneno zapisei: %d\n", count);
        else
            printf("Oshibka zapisi!\n");
    }
    else {
        perror("Oshibka otkrytiya faila");
    }
}

// Poisk tovara
void search(struct Country a[], int n) {
    char product[100];

    printf("Vvedite tovar: ");
    scanf(" %99[^\n]", product);

    printf("\nEksportery:\n");

    for (int i = 0; i < n; i++)
        if (strstr(a[i].exportGoods, product))
            printf("%s\n", a[i].name);

    printf("\nImportery:\n");

    for (int i = 0; i < n; i++)
        if (strstr(a[i].importGoods, product))
            printf("%s\n", a[i].name);
}

int main() {
    struct Country a[100];
    int n = 0, choice, k;

    // Chtenie iz faila
    FILE* f = fopen("base.dat", "rb");

    if (f != NULL) {
        n = fread(a, sizeof(struct Country), 100, f);
        fclose(f);

        printf("Zagruzheno zapisei: %d\n", n);
    }
    else {
        printf("Fail ne naiden. Novaya baza.\n");
    }

    do {
        printf("\n===== MENU =====");
        printf("\n1. Dobavit");
        printf("\n2. Vyvesti");
        printf("\n3. Naiti tovar");
        printf("\n4. Izmenit");
        printf("\n5. Udalit");
        printf("\n0. Vyhod");
        printf("\nVybor: ");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {

        case 1:
            if (n < 100) {
                input(&a[n]);
                n++;
                save(a, n);
            }
            else {
                printf("Baza zapolnena!\n");
            }
            break;

        case 2:
            if (n == 0)
                printf("Baza pusta!\n");

            for (int i = 0; i < n; i++) {
                printf("\nZapis %d\n", i + 1);
                print(a[i]);
            }
            break;

        case 3:
            search(a, n);
            break;

        case 4:
            printf("Nomer zapisi: ");

            if (scanf("%d", &k) == 1) {
                if (k >= 1 && k <= n) {
                    input(&a[k - 1]);
                    save(a, n);
                }
                else {
                    printf("Nevernyi nomer!\n");
                }
            }
            break;

        case 5:
            printf("Nomer zapisi: ");

            if (scanf("%d", &k) == 1) {
                if (k >= 1 && k <= n) {
                    for (int i = k - 1; i < n - 1; i++)
                        a[i] = a[i + 1];

                    n--;
                    save(a, n);
                }
                else {
                    printf("Nevernyi nomer!\n");
                }
            }
            break;

        case 0:
            printf("Konec programmy.\n");
            break;

        default:
            printf("Nevernyi vybor!\n");
        }

    } while (choice != 0);

    return 0;
}