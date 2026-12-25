#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// global variables: rates are used by many functions //
float gold_rate = 394800, silver_rate = 4687;
int day = 25, year = 2026;
char month[10] = "Nov";

// function declarations //
void loadRates();
void showMenu();
float getNumber();
float getRate();
void printTableHeading();
int showRecords();
void newCalculation();
void viewRecords();
void searchRecord();
void deleteRecord();
void updateRates();

int main()
{
    int choice;

    loadRates();

    do
    {
        showMenu();

        /* if the user types a letter, choice becomes 0 (invalid) */
        if (scanf("%d", &choice) != 1)
        {
            choice = 0;
        }
        while (getchar() != '\n');

        if (choice == 1)
        {
            newCalculation();
        }
        else if (choice == 2)
        {
            viewRecords();
        }
        else if (choice == 3)
        {
            searchRecord();
        }
        else if (choice == 4)
        {
            deleteRecord();
        }
        else if (choice == 5)
        {
            updateRates();
        }
        else if (choice == 6)
        {
            system("color 07");
            printf("\n Thank you for using Zakat Calculator.\n");
        }
        else
        {
            printf("\n Invalid choice. Please try again.\n\n");
            system("pause");
        }

    } while (choice != 6);

    return 0;
}

void loadRates()
{
    FILE *fp;

    fp = fopen("rates.txt", "r");
    if (fp != NULL)
    {
        fscanf(fp, "%f %f %d %s %d", &gold_rate, &silver_rate, &day, month, &year);
        fclose(fp);
    }
}

void showMenu()
{
    system("color 0B");
    system("cls");

    printf("====================================================\n");
    printf("                     ZAKAT CALCULATOR               \n");
    printf("====================================================\n");
    printf("Gold Rate   (Last Update: %d %s %d) : %.0f\n", day, month, year, gold_rate);
    printf("Silver Rate (Last Update: %d %s %d) : %.0f\n", day, month, year, silver_rate);
    printf("====================================================\n");
    printf("  1. New Calculation\n");
    printf("  2. View Old Records\n");
    printf("  3. Search a Record\n");
    printf("  4. Delete a Record\n");
    printf("  5. Update Gold / Silver Rates\n");
    printf("  6. Exit\n");
    printf("====================================================\n");
    printf(" Enter your choice : ");
}

float getNumber()
{
    float value;
    int ok;

    do
    {
        ok = scanf("%f", &value);
        while (getchar() != '\n');
        if (ok != 1 || value < 0)
        {
            printf("     Invalid input. Enter a number (0 or more) : ");
        }
    } while (ok != 1 || value < 0);

    return value;
}

float getRate()
{
    float value;
    int ok;

    do
    {
        ok = scanf("%f", &value);
        while (getchar() != '\n');
        if (ok != 1 || value <= 0)
        {
            printf("     Invalid rate. Enter a number above 0 : ");
        }
    } while (ok != 1 || value <= 0);

    return value;
}

void printTableHeading()
{
    printf(" %-4s %-10s %12s %12s %12s %10s\n", "No", "Name", "Total", "Liabilities", "Net Wealth", "Zakat");
    printf("------------------------------------------------------------------\n");
}

int showRecords()
{
    FILE *fp;
    int count = 0;
    char name[50];
    float total, liabilities, net, nisab, zakat;

    fp = fopen("zakat_record.txt", "r");
    if (fp != NULL)
    {
        printTableHeading();

        while (fscanf(fp, "%s %f %f %f %f %f", name, &total, &liabilities, &net, &nisab, &zakat) == 6)
        {
            count++;
            printf(" %-4d %-10.10s %12.2f %12.2f %12.2f %10.2f\n", count, name, total, liabilities, net, zakat);
        }
        fclose(fp);
    }

    return count;
}

void newCalculation()
{
    FILE *fp;
    char name[50];
    float amount[5], total, liabilities, net, nisab, zakat, value;
    int i;

    total = 0;

    system("cls");
    printf("=======================================\n");
    printf("             NEW CALCULATION           \n");
    printf("=======================================\n");
    printf(" Enter your name : ");
    scanf("%49s", name);
    while (getchar() != '\n');
    printf("\n--------- Enter Your Assets ---------\n\n");

    for (i = 0; i < 5; i++)
    {
        if (i == 0)
        {
            printf(" [1] Gold weight in tola (0 if none) : ");
        }
        else if (i == 1)
        {
            printf(" [2] Silver weight in tola (0 if none) : ");
        }
        else if (i == 2)
        {
            printf(" [3] Cash in hand : ");
        }
        else if (i == 3)
        {
            printf(" [4] Savings in bank : ");
        }
        else
        {
            printf(" [5] Business assets value : ");
        }

        value = getNumber();

        if (i == 0)
        {
            amount[i] = value * gold_rate;
        }
        else if (i == 1)
        {
            amount[i] = value * silver_rate;
        }
        else
        {
            amount[i] = value;
        }
    }

    printf("\n------- Enter Your Liabilities -------\n\n");
    printf(" Total debts you have to pay (0 if none) : ");
    liabilities = getNumber();

    for (i = 0; i < 5; i++)
    {
        total = total + amount[i];
    }

    net = total - liabilities;
    if (net < 0)
    {
        net = 0;
    }

    nisab = 52.5 * silver_rate;

    if (net >= nisab)
    {
        zakat = net * 0.025;
        system("color 0A");
    }
    else
    {
        zakat = 0;
        system("color 0C");
    }

    system("cls");

    printf("=======================================\n");
    printf("             ZAKAT SUMMARY             \n");
    printf("=======================================\n");
    printf(" Name             : %s\n", name);
    printf("---------------------------------------\n");
    printf(" Gold Value       : %12.2f\n", amount[0]);
    printf(" Silver Value     : %12.2f\n", amount[1]);
    printf(" Cash             : %12.2f\n", amount[2]);
    printf(" Savings          : %12.2f\n", amount[3]);
    printf(" Business Assets  : %12.2f\n", amount[4]);
    printf("---------------------------------------\n");
    printf(" Total Wealth     : %12.2f\n", total);
    printf(" Liabilities      : %12.2f\n", liabilities);
    printf(" Net Wealth       : %12.2f\n", net);
    printf(" Nisab            : %12.2f\n", nisab);
    printf("=======================================\n");

    if (net >= nisab)
    {
        printf(" Zakat is FARZ on you.\n");
        printf(" Zakat Amount (2.5%%) : %.2f\n", zakat);
    }
    else
    {
        printf(" Your net wealth is below Nisab.\n");
        printf(" Zakat is NOT Farz.\n");
    }
    printf("=======================================\n");

    fp = fopen("zakat_record.txt", "a");
    fprintf(fp, "%s %.2f %.2f %.2f %.2f %.2f\n", name, total, liabilities, net, nisab, zakat);
    fclose(fp);
    printf(" Record saved in zakat_record.txt\n\n");
    system("pause");

}

void viewRecords()
{
    int count;

    system("cls");
    printf("==================================================================\n");
    printf("                           OLD RECORDS                            \n");
    printf("==================================================================\n");

    count = showRecords();

    if (count == 0)
    {
        printf(" No records found.\n");
    }
    else
    {
        printf("------------------------------------------------------------------\n");
        printf(" Total records : %d\n", count);
    }
    printf("==================================================================\n\n");
    system("pause");

}

void searchRecord()
{
    FILE *fp;
    char search[50];
    int count, found;
    char name[50];
    float total, liabilities, net, nisab, zakat;

    system("cls");
    printf("==================================================================\n");
    printf("                          SEARCH A RECORD                         \n");
    printf("==================================================================\n");
    printf(" Enter name to search : ");
    scanf("%49s", search);
    while (getchar() != '\n');
    printf("\n");

    fp = fopen("zakat_record.txt", "r");
    count = 0;
    found = 0;
    if (fp != NULL)
    {
        while (fscanf(fp, "%s %f %f %f %f %f", name, &total, &liabilities, &net, &nisab, &zakat) == 6)
        {
            count++;
            if (strcmp(name, search) == 0)
            {
                if (found == 0)
                {
                    printTableHeading();
                }
                found++;
                printf(" %-4d %-10.10s %12.2f %12.2f %12.2f %10.2f\n", count, name, total, liabilities, net, zakat);
            }
        }
        fclose(fp);
    }

    if (found == 0)
    {
        printf(" No record found for \"%s\".\n", search);
    }
    else
    {
        printf("------------------------------------------------------------------\n");
        printf(" Records found : %d\n", found);
    }
    printf("==================================================================\n\n");
    system("pause");

}

void deleteRecord()
{
    FILE *fp, *temp;
    int count, del, n;
    char name[50];
    float total, liabilities, net, nisab, zakat;

    system("cls");
    printf("==================================================================\n");
    printf("                          DELETE A RECORD                         \n");
    printf("==================================================================\n");

    count = showRecords();

    if (count == 0)
    {
        printf(" No records found.\n");
    }
    else
    {
        printf("==================================================================\n");
        printf(" Enter record number to delete (0 to cancel) : ");
        if (scanf("%d", &del) != 1)
        {
            del = -1;
        }
        while (getchar() != '\n');

        if (del >= 1 && del <= count)
        {
            fp = fopen("zakat_record.txt", "r");
            temp = fopen("temp.txt", "w");
            n = 0;

            while (fscanf(fp, "%s %f %f %f %f %f", name, &total, &liabilities, &net, &nisab, &zakat) == 6)
            {
                n++;
                if (n != del)
                {
                    fprintf(temp, "%s %.2f %.2f %.2f %.2f %.2f\n", name, total, liabilities, net, nisab, zakat);
                }
            }
            fclose(fp);
            fclose(temp);

            remove("zakat_record.txt");
            rename("temp.txt", "zakat_record.txt");

            printf("\n Record %d deleted successfully.\n", del);
        }
        else if (del == 0)
        {
            printf("\n Delete cancelled.\n");
        }
        else
        {
            printf("\n Invalid record number.\n");
        }
    }
    printf("==================================================================\n\n");
    system("pause");

}

void updateRates()
{
    FILE *fp;
    int ok;

    system("cls");
    printf("=======================================\n");
    printf("              UPDATE RATES             \n");
    printf("=======================================\n");

    printf(" New gold rate per tola   : ");
    gold_rate = getRate();

    printf(" New silver rate per tola : ");
    silver_rate = getRate();

    printf(" Date (day month year, e.g. 10 Dec 2026) : ");
    do
    {
        ok = scanf("%d %9s %d", &day, month, &year);
        while (getchar() != '\n');
        if (ok != 3 || day < 1 || day > 31 || year < 2000 || year > 2100)
        {
            printf("     Invalid date. Example 10 Dec 2026 : ");
        }
    } while (ok != 3 || day < 1 || day > 31 || year < 2000 || year > 2100);

    fp = fopen("rates.txt", "w");
    fprintf(fp, "%f %f %d %s %d\n", gold_rate, silver_rate, day, month, year);
    fclose(fp);

    printf("\n Rates updated successfully.\n\n");
    system("pause");

}