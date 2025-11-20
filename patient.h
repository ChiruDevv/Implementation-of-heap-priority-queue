// patient.h
#ifndef PATIENT_H
#define PATIENT_H

#define MAX_PATIENTS 100

// Structure to store patient info
typedef struct {
    int patientID;
    char name[50];
    int severity;
} Patient;

// Priority Queue structure
typedef struct {
    Patient heap[MAX_PATIENTS];
    int size;
} PriorityQueue;

// Function declarations
void initializeQueue(PriorityQueue *pq);
void swap(Patient *a, Patient *b);
void heapifyUp(PriorityQueue *pq, int index);
void heapifyDown(PriorityQueue *pq, int index);
void admitPatient(PriorityQueue *pq, int patientID, char name[], int severity);
void viewNextPatient(PriorityQueue *pq);
void treatNextPatient(PriorityQueue *pq);
void updateSeverity(PriorityQueue *pq, int patientID, int newSeverity);
void loadPatientBatch(PriorityQueue *pq, Patient list[], int count);

// New functions
int getPatientPosition(PriorityQueue *pq, int patientID);
void removePatient(PriorityQueue *pq, int patientID);

#endif
