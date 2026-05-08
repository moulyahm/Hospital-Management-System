#include <stdio.h>
#include <string.h>
#include <strings.h> // for strcasecmp

// --------------------- Structures ---------------------
struct Hospital {
    char name[50];
    char city[50];
    int beds;
    float price;
    float rating;
    int reviews;
};

struct Patient {
    char name[50];
    int age;
};

// --------------------- File Handling ---------------------

// Save hospitals to file
void saveHospitals(struct Hospital hospitals[], int n) {
    FILE *fp = fopen("hospitals.txt", "w");
    if (!fp) { perror("Error opening hospitals.txt"); return; }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s,%s,%d,%.2f,%.1f,%d\n", hospitals[i].name, hospitals[i].city,
                hospitals[i].beds, hospitals[i].price, hospitals[i].rating, hospitals[i].reviews);
    }
    fclose(fp);
}

// Load hospitals from file
int loadHospitals(struct Hospital hospitals[], int max) {
    FILE *fp = fopen("hospitals.txt", "r");
    if (!fp) return 0;
    int count = 0;
    while (count < max &&
           fscanf(fp, "%49[^,],%49[^,],%d,%f,%f,%d\n",
                  hospitals[count].name,
                  hospitals[count].city,
                  &hospitals[count].beds,
                  &hospitals[count].price,
                  &hospitals[count].rating,
                  &hospitals[count].reviews) == 6) {
        count++;
    }
    fclose(fp);
    return count;
}

// Save patients to file
void savePatients(struct Patient patients[][3], int nHospitals) {
    FILE *fp = fopen("patients.txt", "w");
    if (!fp) { perror("Error opening patients.txt"); return; }
    for (int i = 0; i < nHospitals; i++) {
        for (int j = 0; j < 3; j++) {
            fprintf(fp, "%s,%d\n", patients[i][j].name, patients[i][j].age);
        }
    }
    fclose(fp);
}

// Load patients from file
void loadPatients(struct Patient patients[][3], int nHospitals) {
    FILE *fp = fopen("patients.txt", "r");
    if (!fp) return; // file does not exist
    for (int i = 0; i < nHospitals; i++) {
        for (int j = 0; j < 3; j++) {
            fscanf(fp, "%49[^,],%d\n", patients[i][j].name, &patients[i][j].age);
        }
    }
    fclose(fp);
}

// --------------------- Print Functions ---------------------
void printHospital(struct Hospital hosp) {
    printf("Hospital Name: %s\nCity: %s\nBeds: %d\nPrice: $%.2f\nRating: %.1f\nReviews: %d\n\n",
           hosp.name, hosp.city, hosp.beds, hosp.price, hosp.rating, hosp.reviews);
}

void printAllHospitals(struct Hospital hospitals[], int n) {
    for (int i = 0; i < n; i++) printHospital(hospitals[i]);
}

void printPatient(struct Patient patient) {
    printf("Patient Name: %s, Age: %d\n", patient.name, patient.age);
}

// --------------------- Sorting ---------------------
void sortByPrice(struct Hospital hospitals[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (hospitals[j].price > hospitals[j+1].price) {
                struct Hospital temp = hospitals[j];
                hospitals[j] = hospitals[j+1];
                hospitals[j+1] = temp;
            }
}

void sortByBeds(struct Hospital hospitals[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (hospitals[j].beds < hospitals[j+1].beds) {
                struct Hospital temp = hospitals[j];
                hospitals[j] = hospitals[j+1];
                hospitals[j+1] = temp;
            }
}

void sortByName(struct Hospital hospitals[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (strcmp(hospitals[j].name, hospitals[j+1].name) > 0) {
                struct Hospital temp = hospitals[j];
                hospitals[j] = hospitals[j+1];
                hospitals[j+1] = temp;
            }
}

void sortByRating(struct Hospital hospitals[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (hospitals[j].rating < hospitals[j+1].rating ||
                (hospitals[j].rating == hospitals[j+1].rating &&
                 hospitals[j].reviews < hospitals[j+1].reviews)) {
                struct Hospital temp = hospitals[j];
                hospitals[j] = hospitals[j+1];
                hospitals[j+1] = temp;
            }
}

// --------------------- Search ---------------------
void printHospitalsInCity(struct Hospital hospitals[], int n) {
    char city[50];
    int found = 0;
    printf("Enter city: ");
    getchar(); fgets(city, sizeof(city), stdin);
    city[strcspn(city, "\n")] = 0;

    for (int i = 0; i < n; i++) {
        if (strcasecmp(hospitals[i].city, city) == 0) {
            printHospital(hospitals[i]);
            found++;
        }
    }
    if (!found) printf("No hospitals found in %s\n", city);
}

void searchByPriceRange(struct Hospital hospitals[], int n) {
    float min, max; int found = 0;
    printf("Enter min and max price: "); scanf("%f %f", &min, &max);
    for (int i = 0; i < n; i++) {
        if (hospitals[i].price >= min && hospitals[i].price <= max) {
            printHospital(hospitals[i]);
            found++;
        }
    }
    if (!found) printf("No hospitals found in this price range.\n");
}

void emergencyHospital(struct Hospital hospitals[], int n) {
    char city[50]; int found = 0;
    printf("Enter your city for emergency: "); getchar(); fgets(city, sizeof(city), stdin);
    city[strcspn(city, "\n")] = 0;

    for (int i = 0; i < n; i++) {
        if (strcasecmp(hospitals[i].city, city) == 0) {
            printf("\nNearest Hospital for Emergency:\n"); printHospital(hospitals[i]);
            found++; break;
        }
    }
    if (!found) {
        printf("\nNo hospital found in your city. Showing top-rated hospital instead:\n");
        sortByRating(hospitals, n);
        printHospital(hospitals[0]);
    }
}

// --------------------- Main ---------------------
int main() {
    struct Hospital hospitals[100];
    struct Patient patients[100][3];
    int n = loadHospitals(hospitals, 100);

    if (n == 0) { // initialize data if file empty
        n = 5;
        hospitals[0] = (struct Hospital){"Hospital A","X",100,250.0,4.5,100};
        hospitals[1] = (struct Hospital){"Hospital B","Y",150,200.0,4.2,80};
        hospitals[2] = (struct Hospital){"Hospital C","X",200,180.0,4.0,120};
        hospitals[3] = (struct Hospital){"Hospital D","Z",80,300.0,4.8,90};
        hospitals[4] = (struct Hospital){"Hospital E","Y",120,220.0,4.6,110};

        struct Patient defaultPatients[5][3] = {
            {{"Amar",35},{"Manish",45},{"Atul",28}},
            {{"Elvish",62},{"Debolina",18},{"Shruti",55}},
            {{"Zafar",50},{"Rahul",30},{"Priya",40}},
            {{"Amir",22},{"Asif",38},{"Prince",60}},
            {{"Aditya",28},{"Aman",48},{"Sahil",33}}
        };
        memcpy(patients, defaultPatients, sizeof(defaultPatients));

        saveHospitals(hospitals, n);
        savePatients(patients, n);
    } else {
        loadPatients(patients, n);
    }

    int choice;
    do {
        printf("\n===== HOSPITAL MANAGEMENT MENU =====\n");
        printf("1. Print Hospital Data\n");
        printf("2. Print Patient Data\n");
        printf("3. Sort by Price\n");
        printf("4. Sort by Beds\n");
	printf("5. Sort by Name\n");
        printf("6. Sort by Rating\n");
        printf("7. Search by City\n");
        printf("8. Search by Price Range\n");
        printf("9. Emergency Hospital\n");
        printf("10. Exit\n");
        printf("Enter choice: "); scanf("%d", &choice);

        switch(choice) {
            case 1: printAllHospitals(hospitals,n); break;
            case 2:
                for (int i=0;i<n;i++){
                    printf("\nHospital: %s\n", hospitals[i].name);
                    for(int j=0;j<3;j++) printPatient(patients[i][j]);
                }
                break;
            case 3: sortByPrice(hospitals,n); printAllHospitals(hospitals,n); break;
            case 4: sortByBeds(hospitals,n); printAllHospitals(hospitals,n); break;
            case 5: sortByName(hospitals,n); printAllHospitals(hospitals,n); break;
            case 6: sortByRating(hospitals,n); printAllHospitals(hospitals,n); break;
            case 7: printHospitalsInCity(hospitals,n); break;
            case 8: searchByPriceRange(hospitals,n); break;
            case 9: emergencyHospital(hospitals,n); break;
            case 10: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }

        saveHospitals(hospitals,n);
        savePatients(patients,n);
    } while(choice != 10);

    return 0;
}
