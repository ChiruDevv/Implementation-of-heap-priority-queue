// main.c
#include <stdio.h>
#include "patient.h"

int main() {
    PriorityQueue pq;
    initializeQueue(&pq);

    int choice;
    do {
        printf("\n--- Hospital Priority Queue System ---\n");
        printf("1. Admit Patient\n");
        printf("2. View Next Patient\n");
        printf("3. Treat Next Patient\n");
        printf("4. Update Severity\n");
        printf("5. Load Patient Batch\n");
        printf("6. Get Patient Position\n");
        printf("7. Remove Patient\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int id, severity;
            char name[50];
            printf("Enter Patient ID: ");
            scanf("%d", &id);
            printf("Enter Name: ");
            scanf("%s", name);
            printf("Enter Severity (1-10): ");
            scanf("%d", &severity);
            admitPatient(&pq, id, name, severity);
        }

        else if (choice == 2) {
            viewNextPatient(&pq);
        }

        else if (choice == 3) {
            treatNextPatient(&pq);
        }

        else if (choice == 4) {
            int id, sev;
            printf("Enter Patient ID: ");
            scanf("%d", &id);
            printf("Enter New Severity: ");
            scanf("%d", &sev);
            updateSeverity(&pq, id, sev);
        }

        else if (choice == 5) {
            int n;
            printf("Enter number of patients to load: ");
            scanf("%d", &n);
            Patient list[n];
            for (int i = 0; i < n; i++) {
                printf("Patient %d ID: ", i + 1);
                scanf("%d", &list[i].patientID);
                printf("Name: ");
                scanf("%s", list[i].name);
                printf("Severity: ");
                scanf("%d", &list[i].severity);
            }
            loadPatientBatch(&pq, list, n);
        }

        else if (choice == 6) {
            int id;
            printf("Enter Patient ID: ");
            scanf("%d", &id);
            getPatientPosition(&pq, id);
        }

        else if (choice == 7) {
            int id;
            printf("Enter Patient ID to remove: ");
            scanf("%d", &id);
            removePatient(&pq, id);
        }

    } while (choice != 8);

    printf("Exiting system.\n");
    return 0;
}
