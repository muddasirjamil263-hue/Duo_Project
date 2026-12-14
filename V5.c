#include <stdio.h>
#include <string.h>
#define base_rate 100
#define rate_per_kg 50
char tracking_code[10];
char sender[10];
int weight[10];
int status[10];
char destination[10];
double charge[10];
int parcel_count = 0;

void input_parcel(int parcel_count, char tracking_code[10], int status[10], char sender[10], int weight[10], double charge[10]);
void update_parcel(const char tracking_code[10], int status[10], int parcel_count);
void track_parcel(const char tracking_code[10], const int status[10], const char sender[10], const int weight[10], const char destination[10], int parcel_count);
void district_view(const int parcel_count, const char tracking_code[10], const int status[10], const char sender[10], const int weight[10], const char destination[10], const double charge[10]);
void revenue_report(const int parcel_count, const double charge[10]);
void load_file(int parcel_count);
void save_file(int parcel_count);

int main(void) 
{

    int user_input;
    load_file(parcel_count);
    
    
    printf("Welcome to the parcel tracking system.\n");
    printf("===============================================================================\n");
    printf("Please select one of the options below.(Type the No. only)\n");
    printf("1.\t Book a parcel\n");
    printf("2.\t Update the status of a parcel\n");
    printf("3.\t Track a parcel by code\n");
    printf("4.\t View parcels by district\n");
    printf("5.\t View revenue report\n");
    printf("6.\t Save and load\n");
    scanf("%d", &user_input);
    switch(user_input){
        case 1: input_parcel(parcel_count, tracking_code[10], status[10], sender[10], weight[10], destination[10], charge[10]); break;
        case 2: update_parcel(tracking_code[10], status[10], parcel_count); break;
        case 3: track_parcel(tracking_code[10], status[10], sender[10], weight[10], destination[10], parcel_count); break;
        case 4: district_view(parcel_count, tracking_code[10], status[10], sender[10], weight[10], destination[10], charge[10]); break;
        case 5: revenue_report(parcel_count, charge); break;
        case 6: save_file(parcel_count); break;
        default: printf("Invalid option"); break;
    }

    return 0;
}



void update_parcel(const char tracking_code[10], int status[10], int parcel_count)
{
    char temp_input[10];
    int i;
    int found = -1;
    do
    {
        printf("Enter parcel ID: ");
        scanf(" %10s", &temp_input[10]);
        for(i = 0; i < parcel_count; i++)
    {
        if (strcmp(tracking_code[i], temp_input) == 0) 
        {
            printf("Valid code.");
            found = i;
            break;
        }
    }
    if(found > -1)    
        printf("Invalid code. Try again.");
    } 
    while (found == -1);
    printf("Current status: %d\n", status[found]);
    printf("Enter the new status: ");
    scanf(" %d", &status[found]);
    printf("New status is now: %d\n", status[found]);
}





void input_parcel(int parcel_count, char tracking_code[10], int status[10], char sender[10], int weight[10], double charge[10])
{
    if(parcel_count == 10)
        {
        printf("Cannot take any new parcels.");
        return;
        }
    printf("Parcel ID          : ");
    scanf(" %10s", &tracking_code[10]);
    printf("Sender name        : ");
    scanf(" %30s", &sender);
    printf("Destination district      : ");
    scanf(" %c", &destination);


    printf("Enter package weight in grams: ");
    scanf("%d", &weight[parcel_count]);
    charge[parcel_count] = base_rate + ((weight[parcel_count] / 1000.0) * rate_per_kg);
    printf("Charge after fees: %.2f\n", charge);
    parcel_count += 1;
}

void track_parcel(const char tracking_code[10], const int status[10], const char sender[10], const int weight[10], const char destination[10], int parcel_count)
{
    char temp_input[10];
    int i;
    int found = -1;
    do
    {
        printf("Enter parcel ID: ");
        scanf(" %10s", &temp_input[10]);
        for(i = 0; i < parcel_count; i++)
    {
        if (strcmp(tracking_code[i], temp_input) == 0) 
        {
            printf("Valid code.");
            found = i;
            break;
        }
    }
    if(found > -1)    
        printf("Invalid code. Try again.");
    } 
    while (found == -1);
    
    printf("Parcel ID: %10s\n", tracking_code[10]);
    printf("Sender: %s\n", sender);
    printf("Weight: %d\n", weight);
    printf("Destination District: %c\n", destination);
    printf("Status: %d\n", status);
}


void district_view(const int parcel_count, const char tracking_code[10], const int status[10], const char sender[10], const int weight[10], const char destination[10], const double charge[10])
{
    char search_district[10];
    int found = 0;
    int i;

    printf("\n========== VIEW PARCELS BY DISTRICT ==========\n");

    if(parcel_count == 0)
    {
        printf("No parcels have been booked yet.\n");
        return;
    }

    printf("Enter district name: ");
    scanf(" %s", &search_district);

    for (i = 0; i < parcel_count; i++)
        if (strcmp(destination[i], search_district) == 0) 
        {
            printf("\nParcel Found!\n");
            printf("----------------------------------\n");
            printf("Tracking Code : %s\n", tracking_code[i]);
            printf("Sender        : %s\n", sender[i]);
            printf("Destination   : %s\n", destination[i]);
            printf("Weight        : %d grams\n", weight[i]);
            printf("Status        : %c\n", status[i]);
            printf("Charge        : %.2f BDT\n", charge[i]);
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
void revenue_report(const int parcel_count, const double charge[10])
{
    double total_revenue = 0.0;
    int i;

    printf("\n========== REVENUE REPORT ==========\n");

    for(i = 0; i < parcel_count; i++)
    {
        total_revenue += charge[i];
    }

    printf("Total Parcels Booked : %d\n", parcel_count);
    printf("-----------------------------------\n");
    printf("Total Revenue        : %.2f BDT\n", total_revenue);
    printf("===================================\n");
}

void save_file(void)
{
    FILE *fp = fopen("data.txt", "w");
    int i;
    if (fp == NULL) { printf("Cannot open the file.\n"); return; }
    for (i = 0; i < parcel_count; i++)
        fprintf(fp, "%s %s %d %d %s %.2f\n", tracking_code[i], sender[i], weight[i], status[i], destination[i], charge[i]);
    fclose(fp);
    printf("Saved %d parcels\n", parcel_count);
}

void load_file(int parcel_count)
{
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) return;
    while (fscanf(fp, "%s %s %d %d %s %.2f", &tracking_code[parcel_count], &sender[parcel_count], &weight[parcel_count], &status[parcel_count], &destination[parcel_count], &charge[parcel_count]) == 6)
        parcel_count++;
    fclose(fp);
    printf("Loaded %d parcels\n", parcel_count);
}