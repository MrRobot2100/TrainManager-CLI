#ifndef TRAIN_H
#define TRAIN_H

#define MAX_SEATS 20

typedef struct Passenger {
    char name[50];
    struct Passenger *next;
} Passenger;

typedef struct Car {
    int car_number;
    int seats[MAX_SEATS]; // 0 = livre, 1 = ocupado
    Passenger *passenger_list;
    struct Car *next;
} Car;

typedef struct Train {
    char name[50];
    char schedule[50];
    char destination[50]; // Adicione esta linha
    Car *car_list;
    struct Train *next;
} Train;

Train* create_train(const char *name, const char *schedule, const char *destination);
Car* add_car(Car *head, int car_number);
Passenger* add_passenger(Passenger *head, const char *name);
Passenger* remove_passenger(Passenger *head, const char *name);
void print_trains(Train *train_list);
void save_trains(const char *filename, Train *train_list);
Train* load_trains(const char *filename);
void print_seat_layout(Car *car);

#endif