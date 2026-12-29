#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BRIGHT_RED "\033[38m"

#define RESET   "\033[0m"

void listContacts(AddressBook *addressBook) 
{
    for(int i=0; i<addressBook->contactCount-1; i++)
    {
        for(int j=i+1; j<addressBook->contactCount; j++)
        {
            if(addressBook->contacts[i].name[0] >addressBook->contacts[j].name[0])
            {
                Contact temp;
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;

            }
        }
    }

     
        if(addressBook->contactCount==0)
        {
             printf(RED"______________the list is empty_________"RESET);
        }
        else
        {
                
            printf(WHITE"\n----------------------------------------------------------\n"RESET);
            printf(CYAN"|S.No|   NAME                |   PHONE     |   EMAIL                \n"RESET);
            printf(WHITE"----------------------------------------------------------\n"RESET);
            
             for(int i=0;i<addressBook->contactCount;i++)
             {
                
                printf("| %d",i+1);
                printf("  |  %-20s",addressBook->contacts[i].name);

                printf(" |  %s",addressBook->contacts[i].phone);
                printf(" |  %s    \n",addressBook->contacts[i].email);
                
             }
             //printf("___________________________________________\n");
              printf(WHITE"----------------------------------------------------------\n"RESET);

           
           
        }
     }
    
    


void initialize(AddressBook *addressBook) 
{
    


    
    
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
int validate_name(char* name)
{
    for(int i=0;name[i]!='\0';i++)
    {
        if((name[i]>='0'&&name[i]<='9'))
        {
            return 0;
        }
        
    }
    return 1;
    
}
int validate_phone(char*number)
{
    int count=0;
    for(int i=0;number[i]!='\0';i++)
    {
        if(number[0]>='6' && number[0]<='9')
        {
            if(number[i]>='0'&& number[i]<='9')
    
        {
            count++;
        }
        else
        {
        
            return 0;
        }
    }
    }
    if(count==10)
    {
        return 1;
    }
    return 0;
}
int validate_email(char *mail)
{
    int at = 0;
    int dot = 0;

    for(int i = 0; mail[i] != '\0'; i++)
    {
     
        if(mail[i] >= 'A' && mail[i] <= 'Z')
        {
            return 0;
        }

       
        if(mail[i] == ' ')
        {
            return 0;
        }

    
        if(mail[i] == '@')
        {
            at++;

            if(i == 0)
            {
                return 0;
            }

            if(mail[i + 1] == '.')
            {
                return 0;
            }
        }

      
        if(mail[i] == '.')
        {
            dot++;

            if(i == 0)
            {
                return 0;
            }

            if(mail[i + 1] == '@')
            {
                return 0;
            }

            if(mail[i + 1] == '\0')
            {
                return 0;
            }
        }
    }

    if(at == 1 &&(dot == 1||dot==2))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[50];
     //addressBook->contactCount=0;
    
    while(1)
    {
    printf("Enter the name:");
    scanf(" %[^\n]",name);//AddressBook->contacts[AddressBook->contactcount].name);
    int res=validate_name(name);
    if(res==1)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name,name);
        // printf("name=%s\n",addressBook->contacts[addressBook->contactCount].name);
        break;
    }
    else
    {
        printf(RED"Inavlid name try again\n"RESET);

    }
}
char number[50];
    while(1)
    {
    printf("Enter the phone number:");
    scanf("%s", number);//AddressBook->contacts[AddressBook->contactcount].phone);
    int res=validate_phone(number);
    if(res==1)
    {
        int duplicate = 0;
        for(int i=0; i<addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone, number)==0)
            {
                duplicate = 1;
                break;
            }
        }
        if(duplicate==1)
        {
            printf(RED "Phone number already exists, try again\n"RESET);
            continue;
        }
        strcpy(addressBook->contacts[addressBook->contactCount].phone,number);
        break;
        // addressbook->contactcounts++;
    }
    else
    {
        printf(RED"Inavlid number try again\n"RESET);
        

    } 
}
char mail[50];
while(1)
{
printf("Enter the Email ID:");
scanf("%s",mail);//AddressBook->contacts[AddressBook->contactcounts].email,mail);
int res=validate_email(mail);
if(res==1)
{
    strcpy(addressBook->contacts[addressBook->contactCount].email,mail);
    // printf("mail=%s",addressBook->contacts[addressBook->contactCount].email);
    break;
}
else
{
    printf(RED"Invalid Try again\n"RESET);

}
    
}
addressBook->contactCount++;
    printf(GREEN"Contact added successfully\n"RESET);
    
    
    
}


void searchContact(AddressBook *addressBook) 
{
 
    int choice;
    printf("1. Search with name\n 2.search with Phone\n 3.search with Email ID\n");
    printf("Enter the choice:");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
        char search[50];
        char number[50];

        printf("Enter the name for search :");
        scanf("%s",search);

        int j;
        int count=0;
        int found=0;

        if(validate_name(search)==0)
        {
            printf(RED"Invalid name"RESET);
            break;
        }

        for(int i=0;i<addressBook->contactCount;i++)
        {
            j=0;

            while(addressBook->contacts[i].name[j]==search[j])
            {
                if(search[j]=='\0')
                {
                    count++;
                    found=i;
                    break;
                }
                j++;
            }
        }

        if(count==1)
        {
            printf("name=%s\n",addressBook->contacts[found].name);
            printf("phone=%s\n",addressBook->contacts[found].phone);
            printf("email=%s\n",addressBook->contacts[found].email);
        }
        else if(count==0)
        {
            printf(YELLOW"Name not Found"RESET);
        }
        else
        {
            printf("The name is arrived multiples\n");
            printf("enetr the phone number:");
            scanf("%s",number);

            if(validate_phone(number)==0)
            {
                printf(RED"Phone number Invalid"RESET);
            }
            else
            {
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    j=0;

                    while(addressBook->contacts[i].phone[j]==number[j])
                    {
                        if(number[j]=='\0')
                        {
                            printf("name=%s\n",addressBook->contacts[i].name);
                            printf("phone=%s\n",addressBook->contacts[i].phone);
                            printf("email=%s\n",addressBook->contacts[i].email);
                            break;
                        }
                        j++;
                    }
                }
            }
        }

        break;


        case 2:

        printf("Enter the number:");
        scanf("%s",number);

        if(validate_phone(number)==0)
        {
            printf(RED"Phone number Invalid"RESET);
            break;
        }

        found=0;
        int duplicate=0;

        for(int i=0;i<addressBook->contactCount;i++)
        {
            j=0;

            while(addressBook->contacts[i].phone[j]==number[j])
            {
                if(number[j]=='\0')
                {
                    if(duplicate==1)
                    {
                        printf(YELLOW"phone number already exists"RESET);
                        break;
                    }
                    else
                    {
                    duplicate=1;
                    found=1;

                    printf("name=%s\n",addressBook->contacts[i].name);
                    printf("phone=%s\n",addressBook->contacts[i].phone);
                    printf("email=%s\n",addressBook->contacts[i].email);

                    break;
                }
            }
                j++;
            }

            if(found==1)
            {
                break;
            }
        }

        if(found==0 )
        {
            printf(YELLOW"Entered Phone number not found & its laready exists"RESET);
        }

        break;


        case 3:

        char mail[30];

        printf("Enetr the mail With search:");
        scanf("%s",mail);

        if(validate_email(mail)==0)
        {
            printf(RED"Invalid email"RESET);
            break;
        }

        found=0;

        for(int i=0;i<addressBook->contactCount;i++)
        {
            j=0;

            while(addressBook->contacts[i].email[j]==mail[j])
            {
                if(mail[j]=='\0')
                {
                    found=1;

                    printf("name=%s\n",addressBook->contacts[i].name);
                    printf("phone=%s\n",addressBook->contacts[i].phone);
                    printf("email=%s\n",addressBook->contacts[i].email);

                    break;
                }
                j++;
            }

            if(found==1)
            {
                break;
            }
        }

        if(found==0)
        {
            printf(YELLOW"mail not Found"RESET);
        }

        break;
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
int option;

printf("1. Edit the name\n 2. Edit the number\n 3. Edit the Email\n");

printf("Enter the option: ");
scanf("%d", &option);

switch(option)
{
   
case 1:
{
    char name[50];
    char newname[50];
    char newchar;
    char number[20];
    int position;
    int count = 0;

    printf("Enter the name to edit: ");
    scanf("%s", name);

    if(validate_name(name) == 0)
    {
        printf(RED"Invalid name\n"RESET);
        break;
    }

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].name, name) == 0)
        {
            count++;
        }
    }

    if(count > 1)
    {
        printf(GREEN"Multiple contacts found\n"RESET);
        printf("Enter the phone number to edit: ");
        scanf("%s", number);
    }

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].name, name) == 0)
        {
            if(count > 1 && strcmp(addressBook->contacts[i].phone, number) != 0)
            {
                continue;
            }

            int j = 0;

            while(addressBook->contacts[i].name[j] == name[j])
            {
                if(name[j] == '\0')
                {
                    printf(YELLOW"Name found\n"RESET);

                    printf("1. Enter the new name\n");
                    printf("2. Edit the character\n");
                    printf("Enter the option: ");
                    scanf("%d", &option);

                    if(option == 1)
                    {
                        printf("Enter the new name: ");
                        scanf("%s", newname);

                        if(validate_name(newname) == 0)
                        {
                            printf(RED"Invalid name\n"RESET);
                            break;
                        }

                        int k = 0;

                        while(newname[k] != '\0')
                        {
                            addressBook->contacts[i].name[k] = newname[k];
                            k++;
                        }

                        addressBook->contacts[i].name[k] = '\0';
                    }
                    else if(option == 2)
                    {
                        printf("Enter the position: ");
                        scanf("%d", &position);

                        printf("Enter the letter to change: ");
                        scanf(" %c", &newchar);

                        addressBook->contacts[i].name[position] = newchar;
                    }

                    printf("Edited name = %s\n",
                           addressBook->contacts[i].name);

                    break;
                }

                j++;
            }

            break;
        }
    }

    break;
}


    case 2:
    {
        char number[50];
        char newnumber[50];
        char newnum;
        int position;

        printf("Enter the number to edit: ");
        scanf("%s", number);

        if(validate_phone(number) == 0)
        {
            printf(RED"Invalid number\n"RESET);
            break;
        }

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            int j = 0;

            while(addressBook->contacts[i].phone[j] == number[j])
            {
                if(number[j] == '\0')
                {
                    printf(GREEN"Number found\n"RESET);

                    printf("1. Enter the new number\n");
                    printf("2. Edit the number\n");
                    printf("Enter the option: ");
                    scanf("%d", &option);

                    if(option == 1)
                    {
                        printf("Enter the new number: ");
                        scanf("%s", newnumber);

                        if(validate_phone(newnumber) == 0)
                        {
                            printf(RED"Invalid number\n"RESET);
                            break;
                        }

                        int k = 0;

                        while(newnumber[k] != '\0')
                        {
                            addressBook->contacts[i].phone[k] = newnumber[k];
                            k++;
                        }

                        addressBook->contacts[i].phone[k] = '\0';
                    }
                    else if(option == 2)
                    {
                        printf("Enter the position: ");
                        scanf("%d", &position);

                        printf("Enter the digit to change: ");
                        scanf(" %c", &newnum);

                        addressBook->contacts[i].phone[position] = newnum;
                    }

                    printf("Edited number = %s\n",
                           addressBook->contacts[i].phone);

                    break;
                }

                j++;
            }

            if(number[j] == '\0')
            {
                break;
            }
        }

        break;
    }


    case 3:
    {
        char mail[50];
        char newEmail[50];
        char newchar;
        int position;

        printf("Enter the email to edit: ");
        scanf("%s", mail);

        if(validate_email(mail) == 0)
        {
            printf(RED"Invalid Email\n"RESET);
            break;
        }

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            int j = 0;

            while(addressBook->contacts[i].email[j] == mail[j])
            {
                if(mail[j] == '\0')
                {
                    printf(GREEN"Mail found\n"RESET);

                    printf("1. Enter the new Email\n");
                    printf("2. Edit the character\n");
                    printf("Enter the option: ");
                    scanf("%d", &option);

                    if(option == 1)
                    {
                        printf("Enter the new Email: ");
                        scanf("%s", newEmail);

                        if(validate_email(newEmail) == 0)
                        {
                            printf(RED"Invalid Email\n"RESET);
                            break;
                        }

                        int k = 0;

                        while(newEmail[k] != '\0')
                        {
                            addressBook->contacts[i].email[k] = newEmail[k];
                            k++;
                        }

                        addressBook->contacts[i].email[k] = '\0';
                    }
                    else if(option == 2)
                    {
                        printf("Enter the position: ");
                        scanf("%d", &position);

                        printf("Enter the character to change: ");
                        scanf(" %c", &newchar);

                        addressBook->contacts[i].email[position] = newchar;
                    }

                    printf("Edited Email = %s\n",
                           addressBook->contacts[i].email);

                    break;
                }

                j++;
            }

            if(mail[j] == '\0')
            {
                break;
            }
        }

        break;
    }
}

    



    

    


    
}
    


void deleteContact(AddressBook *addressBook)
{
    char name[50];
    char number[11];
    int i, j, found = 0;
    int choice;
    int count=0;

    printf("Enter the name to delete: ");
    scanf("%s", name);
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].name, name) == 0)
        {
            count++;
        }
    }

    if(count > 1)
    {
        printf(GREEN"Multiple contacts found\n"RESET);
        printf("Enter the phone number to DELETE: ");
        scanf("%s", number);
    }


    for(i = 0; i < addressBook->contactCount; i++)
    {
        j = 0;

        while(addressBook->contacts[i].name[j] == name[j] &&
              addressBook->contacts[i].name[j] != '\0')
        {
            j++;
        }

        if(addressBook->contacts[i].name[j] == '\0' &&
           name[j] == '\0')
        {
            found = 1;

            printf(GREEN"Contact found\n"RESET);
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

            printf("\n1. Yes\n");
            printf("2. No\n");
            printf("Enter choice: ");
            scanf("%d", &choice);

            if(choice == 1)
            {
                for(j = i; j < addressBook->contactCount - 1; j++)
                {
                    addressBook->contacts[j] =
                    addressBook->contacts[j + 1];
                }

                addressBook->contactCount--;

                printf(GREEN"Contact deleted successfully\n");
            }
            else
            {
                printf(RED"Delete cancelled\n"RESET);
            }

            break;
        }
    }

    if(found == 0)
    {
        printf(YELLOW"Contact not found\n"RESET);
    }
}
   


