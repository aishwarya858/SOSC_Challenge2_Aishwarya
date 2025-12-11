#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char titles[100][100];    
char contents[100][100];  
int total_notes = 0;      


void save_notes() 
{
        FILE *f = fopen("data.txt", "w"); 
    
    if (f == NULL)
    {
        printf("Error: Cannot save!\n");
        return;
    }

       fprintf(f, "%d\n", total_notes);
       for (int i = 0; i < total_notes; i++) 
    {
        fprintf(f, "%s\n", titles[i]);
        fprintf(f, "%s\n", contents[i]);
    }

    fclose(f);   
    printf(">> Saved successfully!\n");
}

void load_notes() 
{
    FILE *f = fopen("data.txt", "r");
    if (f == NULL) return; 
    fscanf(f, "%d", &total_notes);
    for (int i = 0; i < total_notes; i++)
    {
          fscanf(f, " %[^\n]", contents[i]);
    }
    fclose(f);
}


void add_note() 
{
       if (total_notes >= 100)
    {
        printf("Memory full!\n");
        return;
    }


    printf("Enter Title: ");
    scanf(" %[^\n]", titles[total_notes]); 

    printf("Enter Content: ");
    scanf(" %[^\n]", contents[total_notes]);

    total_notes++; 
    printf(">> Note Added!\n");
}

void view_notes()
 {
    printf("\n--- ALL NOTES ---\n");
    for (int i = 0; i < total_notes; i++)
    {
        printf("ID %d: %s \n  (%s)\n", i, titles[i], contents[i]);
    }
    printf("-----------------\n");
}

void search_notes() 
{
    char keyword[50];
    printf("Search for: ");
    scanf(" %[^\n]", keyword);

    printf("\n--- RESULTS ---\n");
    for (int i = 0; i < total_notes; i++) 
    {
              if (strstr(titles[i], keyword) != 0)
        {
            printf("Found in ID %d: %s\n", i, titles[i]);
        }
    }
}

void delete_note() 
{
    view_notes(); 
    
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    if (id < 0 || id >= total_notes) 
    {
        printf("Invalid ID.\n");
        return;
    }

      for (int i = id; i < total_notes - 1; i++)
    {
        strcpy(titles[i], titles[i+1]);
        strcpy(contents[i], contents[i+1]);
    }

    total_notes--; 
    printf("Note Deleted.\n");
}

int main() 
{
    load_notes(); 
    int choice;

    while(1)
    { 
        printf("\n1. Add   2. View   3. Search   4. Delete   5. Exit\n");
        printf("Action: ");
        scanf("%d", &choice);

        if (choice == 1) add_note();
        else if (choice == 2) view_notes();
        else if (choice == 3) search_notes();
        else if (choice == 4) delete_note();
        else if (choice == 5) 
        {
            save_notes();
            break; 
        }
        else 
        {
            printf("Invalid number.\n");
        }
    }
         return 0;
}