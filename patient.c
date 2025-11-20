// patient.c
#include <stdio.h>
#include <string.h>
#include "patient.h"

// Initialize the queue
void initializeQueue(PriorityQueue *pq) {
    pq->size = 0;
}

// Swap helper
void swap(Patient *a, Patient *b) {
    Patient temp = *a;
    *a = *b;
    *b = temp;
}

// Maintain heap upwards after insertion
void heapifyUp(PriorityQueue *pq, int index) {
    int parent = (index - 1) / 2;
    if (index > 0 && pq->heap[index].severity > pq->heap[parent].severity) {
        swap(&pq->heap[index], &pq->heap[parent]);
        heapifyUp(pq, parent);
    }
}

// Maintain heap downwards after deletion
void heapifyDown(PriorityQueue *pq, int index) {
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int largest = index;

    if (left < pq->size && pq->heap[left].severity > pq->heap[largest].severity)
        largest = left;

    if (right < pq->size && pq->heap[right].severity > pq->heap[largest].severity)
        largest = right;

    if (largest != index) {
        swap(&pq->heap[index], &pq->heap[largest]);
        heapifyDown(pq, largest);
    }
}

// Admit a new patient
void admitPatient(PriorityQueue *pq, int patientID, char name[], int severity) {
    if (pq->size >= MAX_PATIENTS) {
        printf("Queue full! Cannot admit more patients.\n");
        return;
    }
    pq->heap[pq->size].patientID = patientID;
    strcpy(pq->heap[pq->size].name, name);
    pq->heap[pq->size].severity = severity;
    pq->size++;
    heapifyUp(pq, pq->size - 1);
    printf("Patient %s admitted with severity %d.\n", name, severity);
}

// View the most severe patient
void viewNextPatient(PriorityQueue *pq) {
    if (pq->size == 0) {
        printf("No patients in queue.\n");
        return;
    }
    printf("Next patient: ID %d, Name %s, Severity %d\n",
           pq->heap[0].patientID, pq->heap[0].name, pq->heap[0].severity);
}

// Treat the most severe patient
void treatNextPatient(PriorityQueue *pq) {
    if (pq->size == 0) {
        printf("No patients to treat.\n");
        return;
    }

    printf("Treating patient: ID %d, Name %s, Severity %d\n",
           pq->heap[0].patientID, pq->heap[0].name, pq->heap[0].severity);

    pq->heap[0] = pq->heap[pq->size - 1];
    pq->size--;
    heapifyDown(pq, 0);
}

// Update a patient's severity
void updateSeverity(PriorityQueue *pq, int patientID, int newSeverity) {
    for (int i = 0; i < pq->size; i++) {
        if (pq->heap[i].patientID == patientID) {
            pq->heap[i].severity = newSeverity;
            heapifyUp(pq, i);
            heapifyDown(pq, i);
            printf("Updated severity for patient ID %d to %d.\n", patientID, newSeverity);
            return;
        }
    }
    printf("Patient ID %d not found.\n", patientID);
}

// Load a batch of patients
void loadPatientBatch(PriorityQueue *pq, Patient list[], int count) {
    for (int i = 0; i < count; i++) {
        admitPatient(pq, list[i].patientID, list[i].name, list[i].severity);
    }
}

int getPatientPosition(PriorityQueue *pq, int patientID) {
    for (int i = 0; i < pq->size; i++) {
        if (pq->heap[i].patientID == patientID) {
            printf("Patient ID %d is at position %d in the queue.\n", patientID, i + 1);
            return i + 1;
        }
    }
    printf("Patient ID %d not found in the queue.\n", patientID);
    return -1;
}

void removePatient(PriorityQueue *pq, int patientID) {
    for (int i = 0; i < pq->size; i++) {
        if (pq->heap[i].patientID == patientID) {
            printf("Removing patient ID %d (%s)...\n", pq->heap[i].patientID, pq->heap[i].name);
            pq->heap[i] = pq->heap[pq->size - 1];
            pq->size--;
            heapifyUp(pq, i);
            heapifyDown(pq, i);
            printf("Patient ID %d removed successfully.\n", patientID);
            return;
        }
    }
    printf("Patient ID %d not found.\n", patientID);
}
