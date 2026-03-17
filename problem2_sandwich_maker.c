#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

sem_t sig_provider;
sem_t sig_workers[3];
pthread_mutex_t lock_table;

int rounds_to_run;
int exit_flag = 0;

const char *get_item_label(int id) {
    const char *labels[] = {"Bread", "Cheese", "Lettuce"};
    return labels[id];
}

void *provider_task(void *ptr) {
    int i = 0;
    while (i < rounds_to_run) {
        sem_wait(&sig_provider);

        int item1 = rand() % 3;
        int item2;
        while ((item2 = rand() % 3) == item1);

        pthread_mutex_lock(&lock_table);
        printf("Supplier places: %s and %s\n", get_item_label(item1), get_item_label(item2));

        int missing = 3 - (item1 + item2);
        sem_post(&sig_workers[missing]);

        pthread_mutex_unlock(&lock_table);
        i++;
    }

    sem_wait(&sig_provider);
    exit_flag = 1;
    
    for (int j = 0; j < 3; j++) {
        sem_post(&sig_workers[j]);
    }

    return NULL;
}

void *chef_a(void *ptr) {
    for (;;) {
        sem_wait(&sig_workers[0]);
        if (exit_flag) break;

        pthread_mutex_lock(&lock_table);
        printf("Maker A picks up Cheese and Lettuce\nMaker A is making the sandwich...\nMaker A finished making the sandwich and eats it\nMaker A signals Supplier\n\n");
        pthread_mutex_unlock(&lock_table);

        sem_post(&sig_provider);
    }
    return NULL;
}

void *chef_b(void *ptr) {
    for (;;) {
        sem_wait(&sig_workers[1]);
        if (exit_flag) break;

        pthread_mutex_lock(&lock_table);
        printf("Maker B picks up Bread and Lettuce\nMaker B is making the sandwich...\nMaker B finished making the sandwich and eats it\nMaker B signals Supplier\n\n");
        pthread_mutex_unlock(&lock_table);

        sem_post(&sig_provider);
    }
    return NULL;
}

void *chef_c(void *ptr) {
    for (;;) {
        sem_wait(&sig_workers[2]);
        if (exit_flag) break;

        pthread_mutex_lock(&lock_table);
        printf("Maker C picks up Bread and Cheese\nMaker C is making the sandwich...\nMaker C finished making the sandwich and eats it\nMaker C signals Supplier\n\n");
        pthread_mutex_unlock(&lock_table);

        sem_post(&sig_provider);
    }
    return NULL;
}

int main() {
    pthread_t th_p, th_a, th_b, th_c;

    printf("Enter the number of times supplier places ingredients:\n");
    if (scanf("%d", &rounds_to_run) != 1 || rounds_to_run <= 0) {
        printf("Invalid input. N must be greater than 0.\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

    sem_init(&sig_provider, 0, 1);
    for (int i = 0; i < 3; i++) sem_init(&sig_workers[i], 0, 0);
    pthread_mutex_init(&lock_table, NULL);

    pthread_create(&th_p, NULL, provider_task, NULL);
    pthread_create(&th_a, NULL, chef_a, NULL);
    pthread_create(&th_b, NULL, chef_b, NULL);
    pthread_create(&th_c, NULL, chef_c, NULL);

    pthread_join(th_p, NULL);
    pthread_join(th_a, NULL);
    pthread_join(th_b, NULL);
    pthread_join(th_c, NULL);

    sem_destroy(&sig_provider);
    for (int i = 0; i < 3; i++) sem_destroy(&sig_workers[i]);
    pthread_mutex_destroy(&lock_table);

    return 0;
}
