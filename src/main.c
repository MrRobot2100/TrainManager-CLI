#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
#include "train.h"

int main() {
    Train *train_list = load_trains("trains.txt"); // Carrega ao iniciar
    int choice;

    do {
        show_menu();
        printf("Choice: ");
        scanf("%d", &choice);
        getchar(); // Limpa o buffer do teclado

        if (choice == 1) {
            char name[50], schedule[50], destination[50];
            printf("Train Name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0;

            printf("Schedule: ");
            fgets(schedule, sizeof(schedule), stdin);
            schedule[strcspn(schedule, "\n")] = 0;

            printf("Destination: ");
            fgets(destination, sizeof(destination), stdin);
            destination[strcspn(destination, "\n")] = 0;

            Train *new_train = create_train(name, schedule, destination);
            new_train->next = train_list;
            train_list = new_train;

        } else if (choice == 2) {
            char train_name[50];
            printf("Enter train name to select: ");
            fgets(train_name, sizeof(train_name), stdin);
            train_name[strcspn(train_name, "\n")] = 0;

            Train *curr = train_list;
            while (curr && strcmp(curr->name, train_name) != 0)
                curr = curr->next;

            if (curr) {
                int sub_choice;
                do {
                    printf("\n--- Train: %s ---\n", curr->name);
                    printf("1. Add Car\n");
                    printf("2. Add Passenger to Car\n");
                    printf("3. Remove Passenger from Car\n");
                    printf("0. Back\n");
                    printf("Choice: ");
                    scanf("%d", &sub_choice);
                    getchar();

                    if (sub_choice == 1) {
                        int car_number;
                        printf("Car number: ");
                        scanf("%d", &car_number);
                        getchar();
                        curr->car_list = add_car(curr->car_list, car_number);
                    } else if (sub_choice == 2) {
                        int car_number, seat_choice, seat_found = 0;
                        char passenger_name[50];
                        char answer[10];

                        printf("Quer uma carruagem específica? (s/n): ");
                        fgets(answer, sizeof(answer), stdin);
                        answer[strcspn(answer, "\n")] = 0;

                        Car *car = curr->car_list;
                        int car_count = 0;
                        for (Car *tmp = curr->car_list; tmp; tmp = tmp->next) car_count++;

                        if (answer[0] == 's' || answer[0] == 'S') {
                            printf("Carruagens disponíveis: ");
                            for (Car *tmp = curr->car_list; tmp; tmp = tmp->next)
                                printf("%d ", tmp->car_number);
                            printf("\nQual carruagem? ");
                            scanf("%d", &car_number); getchar();
                            car = curr->car_list;
                            while (car && car->car_number != car_number) car = car->next;
                            if (!car) { printf("Carruagem não encontrada.\n"); break; }
                        } else {
                            // Escolher carruagem aleatória com lugar livre
                            int idx = rand() % car_count;
                            car = curr->car_list;
                            for (int i = 0; i < idx; i++) car = car->next;
                        }

                        // Escolher lugar
                        printf("Quer lugar específico? (s/n): ");
                        fgets(answer, sizeof(answer), stdin);
                        answer[strcspn(answer, "\n")] = 0;

                        int seat = -1;
                        if (answer[0] == 's' || answer[0] == 'S') {
                            print_seat_layout(car);
                            printf("Qual lugar (1-%d)? ", MAX_SEATS);
                            scanf("%d", &seat); getchar();
                            seat--;
                            if (seat < 0 || seat >= MAX_SEATS || car->seats[seat]) {
                                printf("Lugar inválido ou ocupado.\n");
                                break;
                            }
                        } else {
                            // Escolher lugar aleatório livre
                            for (int i = 0; i < MAX_SEATS; i++) { 
                                if (!car->seats[i]) { seat = i; break; }
                            }
                            if (seat == -1) { printf("Sem lugares livres.\n"); break; }
                        }

                        printf("Passenger name: ");
                        fgets(passenger_name, sizeof(passenger_name), stdin);
                        passenger_name[strcspn(passenger_name, "\n")] = 0;
                        car->passenger_list = add_passenger(car->passenger_list, passenger_name);
                        car->seats[seat] = 1;
                        printf("Passageiro %s adicionado à carruagem %d, lugar %d.\n", passenger_name, car->car_number, seat+1);
                    } else if (sub_choice == 3) {
                        int car_number;
                        char passenger_name[50];
                        printf("Car number: ");
                        scanf("%d", &car_number);
                        getchar();
                        Car *car = curr->car_list;
                        while (car && car->car_number != car_number)
                            car = car->next;
                        if (car) {
                            printf("Passenger name to remove: ");
                            fgets(passenger_name, sizeof(passenger_name), stdin);
                            passenger_name[strcspn(passenger_name, "\n")] = 0;
                            car->passenger_list = remove_passenger(car->passenger_list, passenger_name);
                        } else {
                            printf("Car not found.\n");
                        }
                    }
                } while (sub_choice != 0);
            } else {
                printf("Train not found.\n");
            }
        } else if (choice == 3) {
            print_trains(train_list);
        }

    } while (choice != 0);

    save_trains("trains.txt", train_list); // Guarda ao sair
    printf("Exiting...\n");
    return 0;
}
