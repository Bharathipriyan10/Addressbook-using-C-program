#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook/*, int sortCriteria*/) 
{
    // Sort contacts based on the chosen criteria
    for(int i=0;i<addressBook->contactCount;i++){
        printf("%-20s\t\t%-15s\t\t%-20s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}



void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	char name[50];
    char phone[50];
    char mail[50];
    int contactcount;
    printf("Enter the name :");
    scanf(" %[^\n]",name);
    number:
    printf("Enter phone number :");
    scanf("%s",phone);
    int val=1;
    if(strlen(phone)!=10)
    {
    val=0;
    }
    else
    {
        for(int i=0;i<10;i++)
        {
            if(phone[i]<'0'||phone[i]>'9')
            {
                val=0;
                break;
            }
        }
    }
      if(!val)
      {
        printf("Enter valid number\n");
        goto number;
      }
    
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            printf("Contact with this phone number already exists\n");
            goto number;
        }
    }
    again:
    printf("Enter e_mail id :");
    scanf("%s",mail);
    if(strstr(mail,".com")==NULL && strstr(mail,"@")==NULL)
    {
        printf("Invalid mail\n");
        goto again;
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,mail)==0)
        {
            printf("Contact with this email already exist\n");
           goto again;
        }
    }
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,mail);   
    addressBook->contactCount++;
    printf("New contact create successfully!");

}

void searchContact(AddressBook *addressBook) 
{ 
    int choice;
    char strname[100];
    char strphone[100];
    char stremail[100];
    int flag;
       printf("\nSearch contact:\n");
       printf("1. Search name\n");
       printf("2. Search phone number\n");
       printf("3. Search email\n");

       printf("Enter the choice:");
       scanf("%d",&choice);
       switch (choice) {
            case 1:
                printf("Enter the name to search: ");
                getchar();
                scanf(" %[^\n]",strname);
                char *p;
                flag=0;
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if((p=strstr(addressBook->contacts[i].name,strname))!=NULL)
                    {
                        flag=1;
                        printf("%s\t\t%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    }
                }
                if(!flag)
                {
                    printf("Contact not found\n");
                }
                break;
            case 2:
            number:
                printf("Enter the phone number to search: ");
                scanf("%s",strphone);
                int flag=1;
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strstr(addressBook->contacts[i].phone,strphone)!=NULL)
                    {
                        flag=0;
                        printf("%s\t\t%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    }
                }
                if(flag)
                {
                    printf("phone number not found ,enter valid number\n");
                    goto number;
                }
                break;
            case 3:
            mail:
                printf("Enter the email to search: ");
                scanf("%s",stremail);
                int count=1;
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strstr(addressBook->contacts[i].email,stremail)!=NULL)
                    {
                        printf("%s\t\t%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        count=0;
                    }
                }
                if(count)
                {
                    printf("email not found,enter valid email\n");
                    goto mail;
                }
                break;
        }
}


void editContact(AddressBook *addressBook)
{
   int choice;
    char strname[100];
    char strphone[100];
    char stremail[100];
    int flag=0;
    int foundindex=-1;
       printf("\nSEARCH CONTACT:\n");
       printf("1. edit name\n");
       printf("2. edit phone number\n");
       printf("3. edit email\n");

       printf("Enter the choice:");
       scanf("%d",&choice);
       switch (choice) {
            case 1:
            name:
                printf("Enter the name to edit: ");
                scanf(" %[^\n]",strname);
                char *p;
                flag=0;
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if((p=strstr(addressBook->contacts[i ].name,strname))!=NULL)
                    {
                        flag=1;
                        printf("%s\t\t%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        foundindex=i;
                    }
                }
                if(!flag)
                {
                    printf("name not found,enter valid name\n");
                    goto name;
                }
                break;
    case 2:
    num:
                   printf("Enter the phone number to edit: ");
                scanf("%s",strphone);
                
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strcmp(addressBook->contacts[i ].phone,strphone)==0)
                    {
                        flag=1;
                        printf("%s\t\t%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        foundindex=i;
                        break;
                    }
                }
                if(!flag)
                {
                    printf("phone number not found ,enter valid phone number\n");
                    goto num;
                }
                break;
            case 3:
            email:
                printf("Enter the email to edit: ");
                scanf("%s",stremail);
                
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strstr(addressBook->contacts[i].email,stremail)!=NULL)
                    {
                        printf("%s\t\t%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        foundindex=i;
                        flag=1;
                        break;
                    }
                }
                if(!flag)
                {
                    printf("email not found,enter valid email\n");
                    goto email;
                }
                break;
            }

                
                char newname[100];
                char newphone[100];
                char newmail[100];
                int choice1;
                printf("1.name\n");
                printf("2.phone\n");
                printf("3.mail\n");
                printf("what you want to edit\n");
                scanf("%d",&choice1);

                switch(choice1)
                {
                    case 1:
                    printf("Enter the name to edit :\n");
                    scanf(" %[^\n]",newname);
                    strcpy(addressBook->contacts[foundindex].name,newname);
                    printf("name updated successfully");
                    break;

                    case 2:
                    printf("Enter the phone to edit :");
                    scanf("%s",newphone);
                    strcpy(addressBook->contacts[foundindex].phone,newphone);
                    printf("phone number updated successfully");
                    break;

                    case 3:
                    again:
                    mail:
                    printf("Enter e_mail id :");
                    scanf("%s",newmail);
                    if(strstr(newmail,".com")==NULL && strstr(newmail,"@")==NULL)
                    {
                     printf("Invalid mail\n");
                    goto again;
                   }

                   for(int i=0;i<addressBook->contactCount;i++)
                   {
                    if(strcmp(addressBook->contacts[i].email,newmail)==0)
                    {
                        printf("Entered email is already exists\n");
                        goto mail;
                    }
                   }
                    strcpy(addressBook->contacts[foundindex].email,newmail);
                    printf("email id updated successfully\n");
                    break;
                }


                
}


void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    char name[50];
    char phone[50];
    char mail[50];
    char new[100];
    int choice,found=0,count=0,i,j,n=1;
   printf("\nDELETE CONTACT:\n");
       printf("1. delete by name\n");
       printf("2. delete by  phone number\n");
       printf("3. delete by email\n");

       printf("Enter the choice:");
       scanf("%d",&choice);
       switch (choice) {
            case 1:
            name:
                printf("Enter the name to delete: ");
                getchar();
                scanf("%[^\n]",name);
                
                for(int i=0;i<addressBook->contactCount;i++)
                {
                 if(strstr(addressBook->contacts[i].name,name)!=NULL)
                 {
                    new[count++]=i;
                    printf("%d.%s\t\t%s\t\t%s\n",n,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    n++;
                    found++;
                    
                 }
                }
                    
                 if(found>0)
                 {
                 int del;
                 printf("Select contact to delete:");
                 scanf("%d",&del);
                 int k=new[del-1];
                 
                  for(j=k;j<addressBook->contactCount-1;j++)
                  {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                  }
                  addressBook->contactCount--;
                  printf("contact delete successfully\n");
                  }
                
                  else{
                    printf("name not found,enter a valid name\n");
                    goto name;
                  }
                
                break;
                case 2:
                phone:
                printf("Enter the phone number to delete: ");
                scanf("%s",phone);
                
                for(i=0;i<addressBook->contactCount-1;i++)
                {
                 if(strcmp(addressBook->contacts[i].phone,phone)==0)
                 {
                    printf("%s\t\t%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    found=1;
                    break;
                 }
                }
                    
                 if(found)
                 {
                  for(j=i;j<addressBook->contactCount-1;j++)
                  {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                  }
                  addressBook->contactCount--;
                  printf("contact delete successfully\n");
                 }
                 else
                 {
                    printf("phone number not found,enter valid phone number\n");
                    goto phone;
                 }
                 
                break;
                mail:
                case 3:
                printf("Enter the mail to delete: ");
                scanf("%s",mail);
                
                for(i=0;i<addressBook->contactCount-1;i++)
                {
                 if(strcmp(addressBook->contacts[i].email,mail)==0)
                 {
                    printf("%s\t\t%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    found=1;
                    break;
                 }
                }
                

                 if(found)
                 {
                  for(j=i;j<addressBook->contactCount-1;j++)
                  {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                  }
                  addressBook->contactCount--;
                  printf("contact delete successfully\n");
                  }
                  else
                  {
                    printf("email not found,enter valid email\n");
                    goto mail;
                  }
                 break;
                 default:
                    break;
                
       }
    }
