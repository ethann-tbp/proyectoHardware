#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

struct t_listanodo{
	int vector [30];
	int cantidad;
};

int grafo [30][30];
int nodosarecorrer[5];
int nodoinicial;
int cant_minima = 30;

sem_t semMaxHebras;
sem_t semMostrar;


void lee_grafo()
{
  FILE * arch;
  char linea  [160], * p, *q;
  int i=0,j,k;


  arch = fopen("grafo.csv","r");
  while ( fgets(linea,160,arch) != NULL)
  {
      if ( i==0) /* lee primera linea = Nodo inicial */
      {
	 nodoinicial = atoi(linea);
	 printf("nodo inicio  = %d \n", nodoinicial);
         i++;
       }else
	{ 
          linea[strlen(linea)-1]=';';     /* reemplaza el \n por ; para que el strtok tome el ultimo numero */		
	  if (i == 1)  /* Segunda linea = Nodos a recorrer */
          {
	     p = strtok(linea,";");   /* encuento el string anterior a un ; que corresponde al nodo */
             for(j=0;j<5;j++)	
	     {	
		nodosarecorrer[j] = atoi(p);     /* lo almaceno en el vector nodosarecorrer */
	        printf("%d \n",nodosarecorrer[j]);
		p = strtok(NULL,";");        /* busco el sigiente ; en el string */
	     }  
	     i++; 
	  } 
           else   /* Desde tercera linea , por cada nodo  lista  sus enlaces */
           {  
	     p = strtok(linea,";");  /* saco el nodo del string */
             j = atoi(p) - 1;
	     k = 0;
             while ((p =strtok(NULL,";")) != NULL)  /* busco cada nodo apuntado que está separado por ; */
	     {
		 grafo [j][k++]= atoi(p);    /* en la matriz grafo, dejo cada enlace del nodo */
	     }
	     grafo[j][k] = -1;  /* inserto al final de la fila un -1 para indicar que no hay mas enlace */
	   }
	}
  }
 }

void imprime_grafo()
{
   int i, j;
   for (i=0;i<30;i++)
   {
      printf("\n nodo %d -> ",i+1);	   
      for (j=0;grafo[i][j] != -1;j++)
	  printf(" - %d",grafo[i][j]);    

   }
}

int envector(int * vec,int nodo)
{
  int * i;	
  for (i=vec;(*i != -1)&&(*i != nodo);i++);

  if ( *i == -1)
	return(0);
  else
        return(1);
}

int nodosvisitados(int * vec)
{
   int i,j=0;
   for (i=0;i<5;j+=envector(vec,nodosarecorrer[i] ),i++);   
   
   return(j);
}

void muestra(struct  t_listanodo lista)
{
  int i;
  /*semaforo de exclusion mutua para que solo 1 hebra pueda mostrar su camino a la vez  y proteger cant_minima que sea sobre escrita */
  sem_wait(&semMostrar);
  /*muestra su camino recorrido*/
  cant_minima = lista.cantidad;
  printf("\n Camino encontrado  tamaño %d = ",lista.cantidad);
  for (i=0;i<lista.cantidad;i++)
  {
      printf(" - %d ",lista.vector[i]); 
  }
  /*levanta el semaforo */
  sem_post(&semMostrar);
}

void recorre_h(t_listanodo lista)
{
   int i,nodo,newnodo;

  if (lista.cantidad < cant_minima){

   nodo = lista.vector[lista.cantidad-1] - 1 ; /* ultimo nodo en lista, resta 1 porque parte de 0 */
   for (i=0;grafo[nodo][i] != -1; i++)    /* recorre los enlaces del nodo */
   {
      newnodo = grafo[nodo][i];
      if (!envector(lista.vector,newnodo))   /* si el nodo no ha sido visitado antes */
      {
        lista.vector[lista.cantidad]=newnodo;
	      lista.vector[lista.cantidad+1] = -1;
	      lista.cantidad++;
	    if (nodosvisitados(lista.vector)==5)
	    {
	        muestra(lista);
		      return ;
      }
	    else
	    {
        /*creo una copia del camino que lleva la hebra*/
        /*se la doy como parametro a la nueva hebra que se vaya a crear */
        /*la nueva hebra recorre el nuevo camino*/
	      recorre_h(lista);
	      lista.cantidad--;
	    }  
      }
    }	   
  }
}

int main()
{
  struct t_listanodo listainicial;
  lee_grafo();	
  imprime_grafo();
  /*Inicializacion del semaforo que mostrara a las hebras que recorran los nodos solicitados*/
  sem_init(&semMostrar,0,1);
  /*Inicializacion del semafoto que limitara la cantidad de hebras a maximo 30 */
  sem_init(&semMaxHebras,0,30);

  listainicial.vector[0]=nodoinicial ;  
  listainicial.vector[1] = -1;      /* posición siguiente con -1, indica fin de enlaces */
  listainicial.cantidad = 1;       /* indica que se han recorrido 1 solo nodo */
  recorre_h(listainicial);        /* llamamos a recorrer lso enlaces del primer nodo */
}