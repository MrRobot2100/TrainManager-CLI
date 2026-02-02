#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "train.h"

Train* create_train(const char *name, const char *schedule, const char *destination) {
    Train *new_train = malloc(sizeof(Train));
    strcpy(new_train->name, name);
    strcpy(new_train->schedule, schedule);
    strcpy(new_train->destination, destination); // Adicione esta linha
    new_train->car_list = NULL;
    new_train->next = NULL;
    return new_train;
}

Car* add_car(Car *head, int car_number) {
    Car *new_car = malloc(sizeof(Car));
    new_car->car_number = car_number;
    for (int i = 0; i < MAX_SEATS; i++) new_car->seats[i] = 0;
    new_car->passenger_list = NULL;
    new_car->next = head;
    return new_car;
}

Passenger* add_passenger(Passenger *head, const char *name) {
    Passenger *new_passenger = malloc(sizeof(Passenger));
    strcpy(new_passenger->name, name);
    new_passenger->next = head;
    return new_passenger;
}


Passenger* remove_passenger(Passenger *head, const char *name) {
    Passenger *curr = head, *prev = NULL;
    while (curr) {
        if (strcmp(curr->name, name) == 0) {
            if (prev)
                prev->next = curr->next;
            else
                head = curr->next;
            free(curr);
            return head;
        }
        prev = curr;
        curr = curr->next;
    }
    return head;
}


void print_trains(Train *train_list) {
    while (train_list) {
        printf("Train: %s (%s) - Destination: %s\n", train_list->name, train_list->schedule, train_list->destination);
        Car *car = train_list->car_list;
        while (car) {
            printf("  Car #%d:\n", car->car_number);
            Passenger *p = car->passenger_list;
            while (p) {
                printf("    Passenger: %s\n", p->name);
                p = p->next;
            }
            car = car->next;
        }
        train_list = train_list->next;
    }
}

void save_trains(const char *filename, Train *train_list) {
    FILE *f = fopen(filename, "w");
    if (!f) return;
    while (train_list) {
        fprintf(f, "TRAIN|%s|%s|%s\n", train_list->name, train_list->schedule, train_list->destination);
        Car *car = train_list->car_list;
        while (car) {
            fprintf(f, "CAR|%d\n", car->car_number);
            Passenger *p = car->passenger_list;
            while (p) {
                fprintf(f, "PASSENGER|%s\n", p->name);
                p = p->next;
            }
            car = car->next;
        }
        train_list = train_list->next;
    }
    fclose(f);
}

Train* load_trains(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return NULL;
    Train *train_list = NULL, *curr_train = NULL;
    Car *curr_car = NULL;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "TRAIN|", 6) == 0) {
            char name[50], schedule[50], destination[50];
            sscanf(line, "TRAIN|%49[^|]|%49[^|]|%49[^\n]", name, schedule, destination);
            Train *new_train = create_train(name, schedule, destination);
            new_train->next = train_list;
            train_list = new_train;
            curr_train = new_train;
            curr_car = NULL;
        } else if (strncmp(line, "CAR|", 4) == 0 && curr_train) {
            int car_number;
            sscanf(line, "CAR|%d", &car_number);
            curr_train->car_list = add_car(curr_train->car_list, car_number);
            curr_car = curr_train->car_list;
        } else if (strncmp(line, "PASSENGER|", 10) == 0 && curr_car) {
            char pname[50];
            sscanf(line, "PASSENGER|%49[^\n]", pname);
            curr_car->passenger_list = add_passenger(curr_car->passenger_list, pname);
        }
    }
    fclose(f);
    return train_list;
}

void print_seat_layout(Car *car) {
    printf("Seats (0 = livre, 1 = ocupado):\n");
    for (int i = 0; i < MAX_SEATS; i++) {
        printf("%2d[%d] ", i+1, car->seats[i]);
        if ((i+1) % 5 == 0) printf("\n");
    }
}