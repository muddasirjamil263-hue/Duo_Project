#include <stdio.h>
#include <string.h>
#define base_rate 100
#define rate_per_kg 50
typedef struct
{
char tracking_code[8];
char sender[21];
int weight;
int status;
char destination[21];
double charge;
} info;
info orders[10];
 
int parcel_count = 0;
 
void user_input(void);
void input_parcel(info orders[]);
void update_parcel(info orders[], const int parcel_count);
void track_parcel(const info orders[], const int parcel_count);
void district_view(const int parcel_count, const info orders[]);
void revenue_report(const int parcel_count, const info orders[]);
void load_file(info orders[]);
void save_file(const int parcel_count, const info orders[]);

int main(void) 
{
    load_file(orders);
    
    printf("Welcome to the parcel tracking system.\n");
    user_input();
 
    return 0;
}
 
void user_input(void)
{
    int temp_input;
    printf("===============================================================================\n");
    printf("Please select one of the options below.(Type the No. only)\n");
    printf("1.\t Book a parcel\n");
    printf("2.\t Update the status of a parcel\n");
    printf("3.\t Track a parcel by code\n");
    printf("4.\t View parcels by district\n");
    printf("5.\t View revenue report\n");
    printf("6.\t Save and load\n");
    printf("7.\t Save and exit\n");
    if (scanf("%d", &temp_input) != 1) temp_input = 0;
    switch(temp_input){
        case 1: input_parcel(orders); user_input(); break; /* will do infinite recursions till case 7 is entered in the newest instance */
        case 2: update_parcel(orders, parcel_count); user_input(); break;
        case 3: track_parcel(orders, parcel_count); user_input(); break;
        case 4: district_view(parcel_count, orders); user_input(); break;
        case 5: revenue_report(parcel_count, orders); user_input(); break;
        case 6: save_file(parcel_count, orders); load_file(orders); user_input(); break;
        case 7: save_file(parcel_count, orders); break;
        default: printf("Invalid option"); user_input(); break;
    }
}
 






void update_parcel(info orders[], const int parcel_count)
{
    char temp_input[10];
    int i;
    int found = -1;
    int retries = 0;
    if (parcel_count == 0)
    {
        printf("No parcels have been booked yet.\n");
        return;
    }
    do
    {
        printf("Enter parcel ID: ");
        if (scanf(" %9s", temp_input) != 1) return;
        for(i = 0; i < parcel_count; i++)
    {
        if (strcmp(orders[i].tracking_code, temp_input) == 0) 
        {
            printf("Valid code.\n");
            found = i;
            break;
        }
    }
        if(found == -1)
        {   
            retries++;
            if(retries == 3)
            {
                printf("Too many retries, returning to menu.\n");
                return;
            }
            printf("Invalid code. Try again.\n");
        }
    

    }
    while (found == -1);

    printf("Current status: %d\n", orders[found].status);
    printf("Enter the new status(0 = to be picked up, 1 = in transit, 2 = out for delivery, 3 = delivered): ");
    if (scanf(" %d", &orders[found].status) != 1) return;
    printf("New status is now: %d\n", orders[found].status);
}
 
 
 
 
 
void input_parcel(info orders[])
{
    if(parcel_count == 10)
        {
        printf("Cannot take any new parcels.");
        return;
        }
    printf("Parcel ID          : ");
    if (scanf(" %7s", orders[parcel_count].tracking_code) != 1) return;
    scanf("%*[^\n]");    /* drop any extra characters */
    printf("Sender name        : ");
    if (scanf(" %20[^\n]", orders[parcel_count].sender) != 1) return;
    scanf("%*[^\n]");
    printf("Destination district      : ");
    if (scanf(" %20[^\n]", orders[parcel_count].destination) != 1) return;
    scanf("%*[^\n]");
 
 
    printf("Enter package weight in grams: ");
    if (scanf("%d", &orders[parcel_count].weight) != 1 || orders[parcel_count].weight <= 0)
    {
        printf("Invalid weight. Parcel not booked.\n");
        return;
    }
    orders[parcel_count].status = 0;
    orders[parcel_count].charge = base_rate + ((orders[parcel_count].weight / 1000.0) * rate_per_kg);
    printf("Charge after fees: %.2f\n", orders[parcel_count].charge);
    parcel_count += 1;
}
 
void track_parcel(const info orders[], const int parcel_count)
{
    char temp_input[10];
    int i;
    int found = -1;
    int retries = 0;
    if (parcel_count == 0)
    {
        printf("No parcels have been booked yet.\n");
        return;
    }
    do
    {
        printf("Enter parcel ID: ");
        if (scanf(" %9s", temp_input) != 1) return;
        for(i = 0; i < parcel_count; i++)
    {
        if (strcmp(orders[i].tracking_code, temp_input) == 0) 
        {
            printf("Valid code.\n");
            found = i;
            break;
        }
    }
        if(found == -1)
        {   
            retries++;
            if(retries == 3)
            {
                printf("Too many retries, returning to menu.\n");
                return;
            }
            printf("Invalid code. Try again.\n");
        }
    

    }
    while (found == -1);
    
    printf("Parcel ID: %s\n", orders[found].tracking_code);
    printf("Sender: %s\n", orders[found].sender);
    printf("Weight: %d\n", orders[found].weight);
    printf("Destination District: %s\n", orders[found].destination);
    printf("Status(0 = to be picked up, 1 = in transit, 2 = out for delivery, 3 = delivered): %d\n", orders[found].status);
}
 
 
void district_view(const int parcel_count, const info orders[])
{
    char search_district[21];
    int found = 0;
    int i;
 
    printf("\n========== VIEW PARCELS BY DISTRICT ==========\n");
 
    if(parcel_count == 0)
    {
        printf("No parcels have been booked yet.\n");
        return;
    }
 
    printf("Enter district name: ");
    if (scanf(" %20[^\n]", search_district) != 1) return;
 
    for (i = 0; i < parcel_count; i++)
        if (strcmp(orders[i].destination, search_district) == 0) 
        {
            printf("\nParcel Found!\n");
            printf("----------------------------------\n");
            printf("Tracking Code : %s\n", orders[i].tracking_code);
            printf("Sender        : %s\n", orders[i].sender);
            printf("Destination   : %s\n", orders[i].destination);
            printf("Weight        : %d grams\n", orders[i].weight);
            printf("Status(0 = to be picked up, 1 = in transit, 2 = out for delivery, 3 = delivered)        : %d\n", orders[i].status);
            printf("Charge        : %.2f BDT\n", orders[i].charge);
            printf("----------------------------------\n");
            found++;
        }
    if(found == 0)
    {
        printf("No parcels found for district: %s\n", search_district);
    }
    else
        printf("%d parcels found for %s.\n", found, search_district);
 
}
void revenue_report(const int parcel_count, const info orders[])
{
    double total_revenue = 0.0;
    int i;
 
    printf("\n========== REVENUE REPORT ==========\n");
 
    for(i = 0; i < parcel_count; i++)
    {
        total_revenue += orders[i].charge;
    }
 
    printf("Total Parcels Booked : %d\n", parcel_count);
    printf("-----------------------------------\n");
    printf("Total Revenue        : %.2f BDT\n", total_revenue);
    printf("===================================\n");
}
 
void save_file(const int parcel_count, const info orders[])
{
    FILE *fp = fopen("data.txt", "w");
    int i;
    if (fp == NULL) { printf("Cannot open the file.\n"); return; }
    for (i = 0; i < parcel_count; i++)
        fprintf(fp, "%s|%s|%d|%d|%s|%.2f\n", orders[i].tracking_code, orders[i].sender, orders[i].weight, orders[i].status, orders[i].destination, orders[i].charge);
    fclose(fp);
    printf("Saved %d parcels\n", parcel_count);
}
 
void load_file(info orders[])
{
    if(parcel_count > 0);
    parcel_count = 0;
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) return;
    while (parcel_count < 10 && fscanf(fp, " %7[^|]|%20[^|]|%d|%d|%20[^|]|%lf", orders[parcel_count].tracking_code, orders[parcel_count].sender, &orders[parcel_count].weight, &orders[parcel_count].status, orders[parcel_count].destination, &orders[parcel_count].charge) == 6)
        parcel_count++;
    fclose(fp);
    printf("Loaded %d parcels\n", parcel_count);
}
