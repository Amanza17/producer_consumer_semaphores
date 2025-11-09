/*
* Copyright (C) 2021 by Roberto Calvo-Palomino
*
*
*  This programa is free software: you can redistribute it and/or modify
*  it under the terms of the GNU General Public License as published by
*  the Free Software Foundation, either version 3 of the License, or
*  (at your option) any later version.
*
*  This program is distributed in the hope that it will be useful,
*  but WITHOUT ANY WARRANTY; without even the implied warranty of
*  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*  GNU General Public License for more details.
*
*  You should have received a copy of the GNU General Public License
*  along with RTL-Spec.  If not, see <http://www.gnu.org/licenses/>.
*
* 	Authors: Roberto Calvo-Palomino <roberto.calvo [at] urjc [dot] es>
*/

// Productor Consumidor solucionado con mutex y variables condición
// Asignatura: Sistemas Distribuidos y Concurrentes
// Universidad Rey Juan Carlos

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_BUFFER 10
#define MAX_DATA_PRODUCER 50
#define SLEEP_TIME 50000



sem_t libres;
sem_t usados;
sem_t mutex;


int n_elems;
int buffer[MAX_BUFFER];


void producer (void) {

  int pos = 0 ;
  int aux_pos = 0;

  for (int i=0; i<MAX_DATA_PRODUCER; i++) {

    sem_wait(&libres);
    sem_wait(&mutex);
    buffer[pos] = i;
    aux_pos = pos;
    pos = (pos + 1) % MAX_BUFFER;
    sem_post(&mutex);

    sem_post(&usados);

    printf("Producer[%d] %d \n", aux_pos, i);
    usleep(SLEEP_TIME);
  }
  pthread_exit(0);
}

void consumer (void) {

  int data = 0;
  int pos = 0;
  int aux_pos = 0;

  for (int i=0; i<MAX_DATA_PRODUCER; i++) {

    sem_wait(&usados);
    sem_wait(&mutex);

    data = buffer[pos];
    aux_pos = pos;
    pos = (pos + 1) % MAX_BUFFER;
    sem_post(&mutex);

    sem_post(&libres);


    printf("Consumer[%d] %d \n", aux_pos, data);
    usleep(SLEEP_TIME*3);
  }
  pthread_exit(0);
}




int main(void)
{
  pthread_t th_consumer, th_producer;

  sem_init(&libres, 0, MAX_BUFFER);
  sem_init(&usados, 0, 0);
  sem_init(&mutex, 0, 1);

  pthread_create(&th_consumer, NULL, (void *)&producer, NULL);
  pthread_create(&th_producer, NULL, (void *)&consumer, NULL);

  pthread_join(th_consumer, NULL);
  pthread_join(th_producer, NULL);

  sem_destroy(&libres);
  sem_destroy(&usados);
  sem_destroy(&mutex);

  return 0;

}
