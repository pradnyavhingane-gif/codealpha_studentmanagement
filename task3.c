#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

int main()
{
    struct Student s;
    FILE *fp, *temp;
    int choice, roll, found;
    char ch;

    while(1)
    {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                fp = fopen("student.txt", "a");

                printf("Enter Roll Number: ");
                scanf("%d", &s.roll);

                printf("Enter Name: ");
                scanf(" %49[^\n]", s.name);

                printf("Enter Marks: ");
                scanf("%f", &s.marks);

                fwrite(&s, sizeof(s), 1, fp);
                fclose(fp);

                printf("\nStudent Added Successfully!\n");
                break;

            case 2:
                fp = fopen("student.txt", "r");

                if(fp == NULL)
                {
                    printf("\nNo Records Found!\n");
                    break;
                }

                printf("\nRoll\tName\t\tMarks\n");
                printf("---------------------------------\n");

                while(fread(&s, sizeof(s), 1, fp))
                {
                    printf("%d\t%s\t\t%.2f\n", s.roll, s.name, s.marks);
                }

                fclose(fp);
                break;

            case 3:
                printf("Enter Roll Number to Search: ");
                scanf("%d", &roll);

                fp = fopen("student.txt", "r");
                found = 0;

                while(fread(&s, sizeof(s), 1, fp))
                {
                    if(s.roll == roll)
                    {
                        printf("\nRecord Found\n");
                        printf("Roll : %d\n", s.roll);
                        printf("Name : %s\n", s.name);
                        printf("Marks : %.2f\n", s.marks);
                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                    printf("\nStudent Not Found!\n");

                fclose(fp);
                break;

            case 4:
                printf("Enter Roll Number to Update: ");
                scanf("%d", &roll);

                fp = fopen("student.txt", "r");
                temp = fopen("temp.txt", "w");

                found = 0;

                while(fread(&s, sizeof(s), 1, fp))
                {
                    if(s.roll == roll)
                    {
                        printf("Enter New Name: ");
                        scanf(" %49[^\n]", s.name);

                        printf("Enter New Marks: ");
                        scanf("%f", &s.marks);

                        found = 1;
                    }

                    fwrite(&s, sizeof(s), 1, temp);
                }

                fclose(fp);
                fclose(temp);

                remove("student.txt");
                rename("temp.txt", "student.txt");

                if(found)
                    printf("\nRecord Updated Successfully!\n");
                else
                    printf("\nStudent Not Found!\n");

                break;

            case 5:
                printf("Enter Roll Number to Delete: ");
                scanf("%d", &roll);

                fp = fopen("student.txt", "r");
                temp = fopen("temp.txt", "w");

                found = 0;

                while(fread(&s, sizeof(s), 1, fp))
                {
                    if(s.roll == roll)
                    {
                        found = 1;
                        continue;
                    }

                    fwrite(&s, sizeof(s), 1, temp);
                }

                fclose(fp);
                fclose(temp);

                remove("student.txt");
                rename("temp.txt", "student.txt");

                if(found)
                    printf("\nRecord Deleted Successfully!\n");
                else
                    printf("\nStudent Not Found!\n");

                break;

            case 6:
                printf("\nThank You!\n");
                exit(0);

            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}
