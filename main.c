//ideas sobre como avanzar en el proyecto:
1.-leer el archivo de texto 
2.-cada nodo sera almacenado sus conexiones en un arreglo 
3.- las hebras tengan un struct donde tengan como atributos :  el arreglo con sus conexiones , el tamaño del arreglo con las conexiones , si paso o no por los nodos solicitados .
4.-crear la funcion donde recorre el arreglo de las hebras , donde entro de esta:
  1.- haya un contador donde se contara si pasa por los nodos solicitados 
  2.- si pasa por los 5 solicitados , cambiamos su atributo para saber que si paso por los 5 solicitados.
5.- una vez pasado todos los nodos buscar las hebras que pasaron por los 5 nodos y mostrarlas
6.-quedarse con el primero que logro pasar por los 5 nodos con el menor tamaño de arreglo
-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
int grafo[30][30]:
int nodosRecorrer[5];
int nodoinicial;
int mejorLargo = 0;
int mejorRuta[100];
sem_t semaforoHebras;
pthread_mutex_t mutexCompartido;
int hebrasActivas = 0;


struct Hebras {
    int *nodosVisitados;
    int largoArreglo;
    int pasoPorLoSolicitado = 0;
}

void *funcionHebra(void *arg){
    //casteo de tipo para la hebra 
  struct Hebras *hebra = (struct Hebras*)arg;
  int contador = 0;
  int i;
  int j;
  int k;
  for(i = 0; i < 5; i++){
    for(j = 0; j < hebra->largoArreglo; j++){
      if(nodosRecorrer[i] == hebra->nodosVisitados[j]){
        contador++;
        break;
      }
    }
  }
  hebra->pasoPorLoSolicitado = contador;
    
  }
  if(hebra->pasoPorLoSolicitado == 5){
    pthread_mutex_locked(&mutexCompartido);

    if(mejorLargo == 0){
      mejorLargo = hebra->largoArreglo;
    
      for(int k = 0; k < mejorLargo; k++){
        mejorRuta[k] = hebra->nodosVisitados[k];
      }
    }
    else if(hebra->largoArreglo < mejorLargo){
      mejorLargo = hebra->largoArreglo;
      for(k = 0; k < mejorLargo; k++){
        mejorRuta[k] = hebra->nodosVisitados[k];
    }
    pthread_mutex_unlock(&mutexCompartido);
    }
  }
  else{
    int c;
    int nodoVecino;
    int yaVisitado = 0;
    int nodoActual = hebra->nodosVisitados[hebra->largoArreglo - 1];
    int filaGrafo = nodoActual - 1;

    for(c = 0; grafo[filaGrafo][c] != -1; c++){
      nodoVecino = grafo[filaGrafo][c];
      for(k = 0; k < hebra->largoArreglo; k++){
        if(hebra->nodosVisitados[k] == nodoVecino){
          yaVisitado = 1;
          break;
        }
      }
      if(yaVisitado == 0){
        struct Hebras *nuevaHebra = (struct Hebras*)malloc(sizeof(struct Hebras));
        memcpy(nuevaHbra, hebra, sizeof(struct Hebras));

        nuevaHebra->nodosVisitados[nuevaHebra->largoArreglo] = nodoVecino;
        nuevaHebra->largoArreglo++;

        phthread_mutex_lock(&mutexCompartido);
        hebrasActivas++;
        pthread_mutex_unlock(&mutexCompartido);

        sem_wait(&semaforoHebras);
        pthread_create(&(nuevaHebra->idHebra), NULL, funcionHebra, (void*)nuevaHebra);
        pthread_detach(nuevaHebra->idHebra);
      }      
    }
  }
}


  
  

void leerGrafo(){
    FILE *archivo;
    char lineaTexto[200], *particion;
    int i = 0, b , c = 0;
    //abrir archivo
    archivo = fopen("grafo.csv","r");
    //leer las lineas
    while (fgets(lineaTexto,200,archivo) != NULL){
        //primera linea (nodo inicial)
        if (i == 0){
            nodoinicial = atoi(lineaTexto);
            printf("Nodo inicial : %d",nodoinicial);
            i++;
        }
        //dejar un ; al final de cada linea de texto para poder separarlos con ;
        lineaTexto[strlen(lineaTexto) - 1] =';';
        //segunda linea (nodos a recorrer)
        if (i == 1){
            //saca el primero antes del ; , es decir el numero del nodo
            particion = strtok(lineaTexto,";");
            for (b = 0 ; b < 5 ; b++){
                nodosRecorrer[b] = atoi(particion);
                // indicamos que saque la siguiente particion
                particion = strtok(NULL,";");
            }
            i++;
        }else{
            //lectura de los nodos con sus conexiones
            particion = strtok(lineaTexto,";");
            b = atoi(particion) - 1;
            //empezamos a sacar las conexiones
            while ((particion = strtok(NULL,";")) != NULL){
                grafo[b][c] = atoi(particion);
                c++;
            }
            //indica el final de la fila
            grafo[b][c] = -1;
        }
    }
}

int main(){

  //inicializamos el semaforo y el mutex
  sem_init(&semaforoHebras, 0, 40);
  pthread_mutex_init(&mutexCompartido, NULL);
    
  """
  pthread_t Hebras[50];
  Hebras *hebras[50];
  int i;
  for (i = 0 ; i < 50 ; i++){
    pthread_create(&Hebras[i],NULL,funcionHebra,(void*)hebras[i]);
    }
  """

  //se carga el archivo y se llena el grafo
  leerGrafo();
  struct Hebras *hebraInicial = (struct Hebras*)malloc(sizeof(struct Hebras));
  hebraInicial->nodosVisitados[0] = nodoinicial;
  hebraInicial->largoArreglo = 1;

  //se crea la hebra inicial
  phthread_mutex_lock(&mutexCompartido);
  hebrasActivas++;
  pthread_mutex_unlock(&mutexCompartido);    

  //se verifica el espacio para iniciar la hebra e inicia la hebra
  sem_wait(&semaforoHebras);
  pthread_create(&(hebraInicial->idHebra), NULL, funcionHebra, (void*)hebraInicial);
  pthread_detach(hebraInicial->idHebra);

  //espera que las hebras terminen
  while(1){
    phthread_mutex_lock(&mutexCompartido);
    if(hebrasActivas == 0){
      pthread_mutex_unlock(&mutexCompartido);
      break;
    }
    pthread_mutex_unlock(&mutexCompartido);
  }

  //se muestra mejor ruta y limpiamos
  if(mejorLargo != 0){
    int i;
    for(i = 0; i < mejorLargo; i++){
      printf("%d ", mejorRuta[i]);
    }
    printf("\n");
  }
  sem_destroy(&semaforoHebras);
  phthread_mutex_destroy(&mutex_compartido);

  return 0;
}
