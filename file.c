#include <stdio.h>
#include "contact.h"
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.txt", "w");
    if(fp == NULL) {
        printf("file can't open\n");
        return;
    }
    fprintf(fp, "%d\n", addressBook->contactCount);
    for(int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fp, "%s,%s,%s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    fclose(fp);
    printf("contacts saved successfully\n");
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.txt", "r");
    if(fp == NULL) {
        addressBook->contactCount = 0;
        return;
    }
    int count = 0;
    fscanf(fp, "%d\n", &count);
    for(int i = 0; i < count; i++) {
        fscanf(fp, " %49[^,],%19[^,],%49[^\n]\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    addressBook->contactCount = count;
    fclose(fp);
    printf("Loaded %d contacts\n", count);
}