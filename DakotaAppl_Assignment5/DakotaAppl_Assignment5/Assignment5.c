/*
 * Assignment5.c
 * Date Created: 10/20/2025
 * Date Last Modified: 10/23/2025
 * Author: Dakota Appl
 * KUID: 3175599
 * Description: Program implements a max heap for emails based on priority
 *              following commands from an input file
 * Outside Sources Used: Microsoft Copilot (limited usage)
 */

#include <stdio.h>  //for file I/O and printing and scanning
#include <string.h> //for string manipulation

#define MAX_HEAP 100    //maximum size for the heap

typedef struct {
    char sender[50]; //sender variable to hold sender name
    char subject[200];  //subject variable to hold subject
    char date[20];  //date variable to hold date sent
    int priority;   //priority variable to hold priority as an integer
} Email;    //struct to hold email information

typedef struct {
    Email data[MAX_HEAP];   //array to hold emails in the heap
    int size;   //add a size for the heap for counting
} MaxHeap;  //struct to hold the max heap

/*
 * Get priority function to return priority based on sender name with priority levels:
 * Boss: 5
 * Subordinate: 4
 * Peer: 3
 * ImportantPerson: 2
 * OtherPerson: 1
 * If there are no matches, return 0
 */
int get_priority(const char *sender) {
    if (strcmp(sender, "Boss") == 0) return 5;
    if (strcmp(sender, "Subordinate") == 0) return 4;
    if (strcmp(sender, "Peer") == 0) return 3;
    if (strcmp(sender, "ImportantPerson") == 0) return 2;
    if (strcmp(sender, "OtherPerson") == 0) return 1;
    return 0;
}

/*
 * Swap function to swap places of two emails in the heap using a temp variable to hold one email during the swap
 */
void swap(Email *a, Email *b) {
    Email temp = *a;
    *a = *b;
    *b = temp;
}

/*
 * Given by Microsoft Copilot:
 * Upheap function to maintain max heap property after insertion
 * Swaps the new email with its parent if the new email has a higher priority
 */
void upheap(MaxHeap *heap, int index) {
    if (index == 0) return;
    int parent = (index - 1) / 2;
    if (heap->data[index].priority > heap->data[parent].priority) {
        swap(&heap->data[index], &heap->data[parent]);
        upheap(heap, parent);
    }
}

/*
 * Insert function to insert a new email into the heap
 * Performs upheap to keep max heap property
 * Increments size to reflect new email being added
 */
void insert(MaxHeap *heap, Email e) {
    if (heap->size >= MAX_HEAP) return;
    heap->data[heap->size] = e;
    upheap(heap, heap->size);
    heap->size++;
}

/*
 * Given by Microsoft Copilot:
 * Downheap function to maintain max heap property after removal
 * Swaps the root email with the larger child if the child has a higher priority
 */
void downheap(MaxHeap *heap, int index) {
    int left = 2*index + 1;
    int right = 2*index + 2;
    int largest = index;

    if (left < heap->size && heap->data[left].priority > heap->data[largest].priority)
        largest = left;
    if (right < heap->size && heap->data[right].priority > heap->data[largest].priority)
        largest = right;

    if (largest != index) {
        swap(&heap->data[index], &heap->data[largest]);
        downheap(heap, largest);
    }
}

/*
 * Peek function to return the email at the max of the heap without taking it out
 * If the heap is empty, return a blank email
 */
Email peek(MaxHeap *heap) {
    if (heap->size > 0)
        return heap->data[0];
    else {
        Email empty = {"", "", "", 0};
        return empty;
    }
}

/*
 * Remove max function to remove the email at the max of the heap
 * Decrements size to reflect email being removed
 * Performs the downheap function to keep the max heap property
 */
void remove_max(MaxHeap *heap) {
    Email max = heap->data[0];
    heap->data[0] = heap->data[heap->size-1];
    heap->size--;
    downheap(heap, 0);
}

int count(MaxHeap *heap) {
    return heap->size; //return the size of the heap
}

int main() {
    MaxHeap heap = {.size = 0}; //initialize heap with a size of 0

    printf("Please enter the name of the input file: ");
    char filename[100]; //variable to hold filename
    scanf("%s", filename);  //collect the filename from the user

    FILE *file = fopen(filename, "r"); //attempt to open the file
    if (!file) {    //if the file fails to open, print an error and exit
        perror("Error opening file");
        return 1;
    }

    char line[256]; //variable to hold each line of the file
    while (fgets(line, sizeof(line), file)) {   //while there is a line to read from the file
        line[strcspn(line, "\r\n")] = '\0'; //remove newline characters from the line
        if (strlen(line) == 0) continue;    //skip any empty lines

        char temp[256]; //temporary variable to hold the line when manipulating
        strcpy(temp, line); //copy the line into the temp variable

        if (strncmp(temp, "EMAIL ", 6) == 0) {  //if the line starts with "EMAIL "
            char *args = temp + 6;  //pointer to the arguments after "EMAIL "
            char *sender = strtok(args, ",");   //tokenize the arguments by commas
            char *subject   = strtok(NULL, ",");    //get the subject
            char *date      = strtok(NULL, ",");    //get the date

            Email e;    //create a new email struct
            if (sender) { strcpy(e.sender, sender); e.priority = get_priority(sender); }    //set sender and priority in the email
            if (subject) strcpy(e.subject, subject);    //set subject in the email
            if (date) strcpy(e.date, date); //set date in the email

            insert(&heap, e);   //insert the email into the heap
        }
        else if (strcmp(line, "COUNT") == 0) {  //if the line is "COUNT"
            printf("There are %d emails to read.\n", count(&heap)); //print the number of emails in the heap
        }
        else if (strcmp(line, "NEXT") == 0) {   //if the line is "NEXT"
            if (heap.size > 0) {    //if the heap is not empty
                Email next = peek(&heap);   //look at the next email without removing it and print its contents
                printf("Next email:\n\tSender: %s\n\tSubject: %s\n\tDate: %s\n\n", next.sender, next.subject, next.date);
            } else {    //if the heap is empty, print that it is empty
                printf("Heap empty\n");
            }
        }
        else if (strcmp(line, "READ") == 0) {   //if the line is "READ"
            if (heap.size > 0) {    //if the heap is not empty
                remove_max(&heap);  //remove the highest priority email from the heap
            } else {    //if the heap is empty, print that it is empty
                printf("Heap empty\n");
            }
        }
    }

    fclose(file);   //close the file when done
    return 0;   //exit successfully
}