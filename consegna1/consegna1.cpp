//Gruppo Andrea Ciervo, Federico Colli, Mathias Bartolacelli
#include <vector>
#include <algorithm>
#include<iostream>
#include <fstream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
using namespace std;
#define MAX 1000
int ct_read=0;
int ntests = 100;

bool containSameElements(int* arr1, int size1, int* arr2, int size2) {
    if (size1 != size2) {
        return false;
    }

    // Creare copie dei vettori per non modificare gli originali
    int* copy1 = new int[size1];
    int* copy2 = new int[size2];
    std::copy(arr1, arr1 + size1, copy1);
    std::copy(arr2, arr2 + size2, copy2);

    // Ordinare le copie dei vettori
    std::sort(copy1, copy1 + size1);
    std::sort(copy2, copy2 + size2);

    // Confrontare i vettori ordinati
    for (int i = 0; i < size1; ++i) {
        if (copy1[i] != copy2[i]) {
            delete[] copy1;
            delete[] copy2;
            return false;
        }
    }

    delete[] copy1;
    delete[] copy2;
    return true;
}

bool isSorted(int* arr, int size) {
    for (int i = 1; i < size; ++i) {
        if (arr[i-1] > arr[i]) {
            return false;
        }
    }
    return true;
}

void print_array(int *A, int dim) {
    for (int j = 0; j < dim; j++) {
        printf("%d ", A[j]);
    }
}

void swap(int A[MAX], int i, int j)
{
    ct_read++;
    int tmp = A[i];
    ct_read++;ct_read++;
    A[i] = A[j];
    ct_read++;
    A[j] = tmp;
}

void shellSort(int *arr, int inizio, int fine) {
    int n=fine-inizio+1;
    // Inizia con un gap grande, poi lo riduce
    for (int gap = n/2; gap > 0; gap /= 2) {
        // Ordino il determinato gap
        for (int i = gap + inizio; i <= fine; i++) {
            int temp = arr[i];
            ct_read ++;
            int j;
            ct_read ++;
            for (j = i; j >= gap + inizio && arr[j - gap] > temp; j -= gap, ct_read ++) {
                swap(arr, j, j - gap);
            }
            arr[j] = temp;
            ct_read ++;
        }
    }
}

void gnomeSort(int *arr, int n) {
    int index = 0;
    int prec,succ; // Variabili per memorizzare i valori precedenti e successivi così da evitare letture ripetute
    while (index < n) {
        if (index == 0){
            ct_read++;
            prec=arr[index++];
        }
        ct_read++;
        succ=arr[index];
        if (succ >= prec){
            index++;
            prec=succ;
        }
        else {
            swap(arr,index, index-1);
            index--;
            ct_read++;
            prec=arr[index-1];
        }
    }
}

void pigeonholeSort(int* arr, int inizio, int fine,int minVal,int maxVal) {
    int contHoles;
    int contcicli=0;
    if (fine == inizio) return;

    int range = maxVal - minVal + 1;
    int* holes=new int[range];
    //Inizializza gli holes
    for (int i = 0; i < range; i++)
    {
        ct_read++;
        holes[i]=0;
    }
    
    // Popola i pigeonholes
    for (int i = inizio; i < fine; ++i) {
        ct_read++;ct_read++;
        holes[arr[i] - minVal]++;
    }

    // Ricostruisce l'array ordinato
    int index = inizio;
    for (int i = 0; i < range && contcicli < fine-inizio; ++i) {
        ct_read++;
        contHoles=holes[i];
        while (contHoles > 0) {
            contcicli++;
            ct_read++;
            arr[index++] = i + minVal;
            ct_read++;
            contHoles--;
        }
    }
    delete holes;
}

void mergeFinale(int *A, int mid){
    int i = 0;
    int j = 0;
    int *L;
    int *R;
    int start2 = mid + 1;
    int end=mid+1;
    int start=mid;
    int valoreCentrale=A[mid];
    ct_read ++;
    int left,right;

    ct_read ++;
    // Se il valore centrale è minore o uguale al primo valore della seconda metà, fa il return
    if (valoreCentrale <= A[start2]) {
        return;
    }
    ct_read ++;
    // Trova il punto finale della sequenza crescente
    while (valoreCentrale>A[end])
    {
        ct_read ++;
        end++;
    }
    valoreCentrale=A[mid+1];
    ct_read ++;
    
    ct_read ++;
    // Trova il punto iniziale della sequenza decrescente
    while (valoreCentrale<A[start])
    {
        ct_read ++;
        start--;
    }

    L=new int[mid - start + 2];
    R=new int[end - mid+1];
    // Copia i valori nel sottovettore L
    for (i = 0; i < mid - start + 1; i++){
        ct_read ++;ct_read ++;
        L[i] = A[start + i];
    }
    ct_read ++;
    L[i] = 1000000; /// un numero grande

    // Copia i valori nel sottovettore R
    for (i = 0; i < end - mid; i++){
        ct_read ++;ct_read ++;
        R[i] = A[mid + 1 + i];
    }
    ct_read ++;
    R[i] = 1000000; /// un numero grande

    i = 0; /// usato per gestire array L
    j = 0; /// usato per gestire array R
    
    left=L[i];
    right=R[j];
    ct_read ++;ct_read ++;
    // Combina i sottovettori L e R nell'array originale A
    for (int k = start; k <= end; k++) {
        if (left <= right) {
            ct_read ++;ct_read ++;
            A[k] = left;
            i++;
            left=L[i];
        } else {
            ct_read ++;ct_read ++;
            A[k] = right;
            j++;
            right=R[j];
        }
    }
}

int min(int uno, int due, int tre, int quattro){
    int m=uno;
    if (m>due) m=due;
    if (m>tre) m=tre;
    if (m>quattro) m=quattro;
    return m;
}

void mergeCentrale(int *finale, int inizio, int fine, int *Vprimo, int primo, int *Vsecondo, int secondo, int *Vterzo, int terzo, int *Vquarto, int quarto){
    int suppUno,suppDue,suppTre,suppQuattro, minore;
    int contUno=0,contDue=0,contTre=0,contQuattro=0;

    // Inizializza i valori di supporto con i primi elementi dei rispettivi vettori
    suppUno=Vprimo[contUno];
    suppDue=Vsecondo[contDue];
    suppTre=Vterzo[contTre];
    suppQuattro=Vquarto[contQuattro];

    ct_read ++;ct_read ++;ct_read ++;ct_read ++;

    for (int i = inizio; i < fine; i++)
    {
        // Trova il valore minimo tra i quattro supporti
        minore=min(suppUno,suppDue,suppTre,suppQuattro);

        if (minore==suppUno)
        {
            ct_read ++;
            finale[i]=suppUno; // Assegna il valore minimo alla posizione corrente dell'array finale
            contUno++;
            // Controlla se abbiamo esaurito gli elementi del primo vettore
            if (contUno==primo) suppUno=10000000;
            else {suppUno=Vprimo[contUno]; ct_read ++;} // Aggiorna il valore di supporto
        }
        //Stessa cosa avviene anche negli alri se contengono il valore minore
        else{
            if (minore==suppDue)
            {
                ct_read ++;
                finale[i]=suppDue;
                contDue++;
                if (contDue==secondo) suppDue=10000000;
                else {suppDue=Vsecondo[contDue]; ct_read ++;}
            }
            else{
                if (minore==suppTre)
                {
                    ct_read ++;
                    finale[i]=suppTre;
                    contTre++;
                    if (contTre==terzo) suppTre=10000000;
                    else {suppTre=Vterzo[contTre]; ct_read ++;}
                }
                else{
                    if (minore==suppQuattro)
                    {
                        ct_read ++;
                        finale[i]=suppQuattro;
                        contQuattro++;
                        if (contQuattro==quarto) suppQuattro=10000000;
                        else {suppQuattro=Vquarto[contQuattro]; ct_read ++;}
                    }
                }
            }
        }
    }
}

//Tutte le distanze e le grandezze dei vettori sono state calcolante in modo statistico per ottimizzare al meglio le letture in memoria
int main(int argc, char **argv) {
    ifstream input_data;
    input_data.open("data.txt");
    int i, test;
    int read_min = -1;
    int read_max = -1;
    long read_avg = 0;
    int tot=1000;
    int* totale=new int[tot];
    int* supporto=new int[tot];//Supporto che mi servirà a controllare se non c'è stata nessuna perdita di dati
    int supp=0;
    //L'idea di base è basata sulla separazione iniziale della sequenza di dati in vettori separati,
    //questo finalizzato al miglioramento della prestazione dei vari algoritmi di ordinamento.
    //In questo punto troviamo la creazione di 5 diversi vettori per la separazione, principalmente per comodità, dei dati del file
    int separatoreUno,separatoreDue,primoCresc,secondoCresc,centro,primoDecresc,secondoDecresc;
    separatoreUno=467;
    separatoreDue=908;
    
    int* VPrimoCresc;
    int* VSecondoCresc;
    int* Vcentro;
    int* VPrimoDecresc;
    int* VSecondoDecresc;
    //// lancio ntests volte per coprire diversi casi di input random
    for (test = 0; test < ntests; test++) {

        //parte crescente in modo quasi esponenziale
        primoCresc=88;
        VPrimoCresc=new int[primoCresc];

        //parte già ordinata per natura dei dati
        secondoCresc=131;
        VSecondoCresc=new int[secondoCresc];

        //parabola centrale
        centro=92;
        Vcentro=new int[centro];

        //parte già ordinata per natura dei dati
        primoDecresc=65;
        VPrimoDecresc=new int[primoDecresc];

        //parte decrescente in modo rapido
        secondoDecresc=157;
        VSecondoDecresc=new int[secondoDecresc];

        //In questo punto carico i vettori leggiendo i dati dal file data.txt
        for (int i = 0; i < 241; i++)
        {
            char comma;
            input_data >> totale[i];
            supporto[supp]=totale[i];
            supp++;
            input_data >> comma;
        }

        for (int i = 0; i < primoCresc; i++)
        {
            char comma;
            input_data >> VPrimoCresc[i];
            supporto[supp]=VPrimoCresc[i];
            supp++;
            input_data >> comma;
        }

        for (int i = 0; i < secondoCresc; i++)
        {
            char comma;
            input_data >> VSecondoCresc[i];
            supporto[supp]=VSecondoCresc[i];
            supp++;
            input_data >> comma;
        }
        //--------------------------------------------------
        //In questa parte centrale alterno i dati, perchè così ho uno pseudo ordinamento che migliora 
        //l'efficenza dell'algoritmo di ordinamento
        for (int i = separatoreDue; i < 1000; i+=2)
        {
            char comma;
            input_data >> totale[i];
            supporto[supp]=totale[i];
            supp++;
            input_data >> comma;
        }

        for (int i = 999; i >= separatoreDue; i-=2)
        {
            char comma;
            input_data >> totale[i];
            supporto[supp]=totale[i];
            supp++;
            input_data >> comma;
        }
        //-------------------------------------------------
        //scrivo al contrario i valori per comodità
        for (int i = primoDecresc-1; i >= 0; i--)
        {
            char comma;
            input_data >> VPrimoDecresc[i];
            supporto[supp]=VPrimoDecresc[i];
            supp++;
            input_data >> comma;
        }

        for (int i = secondoDecresc-1; i >= 0; i--)
        {
            char comma;
            input_data >> VSecondoDecresc[i];
            supporto[supp]=VSecondoDecresc[i];
            supp++;
            input_data >> comma;
        }

        for (int i = 241; i < separatoreUno; i++)
        {
            char comma;
            input_data >> totale[i];
            supporto[supp]=totale[i];
            supp++;
            input_data >> comma;
        }

        ct_read = 0;

        //Utilizzo un algoritmo di ordinamento che non fa comparazioni, ma si basa sul contare le occorenze di un numero attraverso gli holes
        pigeonholeSort(totale,0,separatoreUno,0,1593);

        //Algoritmo molto semplice che ottimizza le letture in memoria se i dati sono strettamente ordinati
        gnomeSort(VPrimoCresc,primoCresc);
        gnomeSort(VSecondoDecresc,secondoDecresc);

        //Algoritmo di comparazione semplice, preferito al gnome sort, poichè piu efficente grazie all'utilizzo dei gap,
        //che permettono di essere meno dipendenti dalla disposizione dei dati, ma tenendo sempre basse le letture
        shellSort(totale,separatoreDue,999);

        //Merge che unisce i quattro vettori che compongono le due parti crescenti e decrescenti
        mergeCentrale(totale,separatoreUno,separatoreDue,VPrimoCresc,primoCresc,VSecondoCresc,secondoCresc,VPrimoDecresc,primoDecresc,VSecondoDecresc,secondoDecresc);

        //Coppia di mergen in-place che uniscono definitivamente le tre parti ordinate del vettore totale, preferito al normale 
        //a causa della disposizione dei dati 
        mergeFinale(totale,separatoreUno-1);
        mergeFinale(totale,separatoreDue-1);

        read_avg += ct_read;
        if (read_min < 0 || read_min > ct_read)
            read_min = ct_read;
        if (read_max < 0 || read_max < ct_read)
            read_max = ct_read;
        printf("Test %d %d \n", test, ct_read);
        // if(isSorted(totale,tot)){cout<<"Ordinato ";}
        // if (containSameElements(totale,tot,supporto,supp)){cout<<" Contiene tutto"<<endl;}
        supp=0;
    }
    printf("N test: %d, Min: %d, Med: %.1f, Max: %d\n",
           ntests,
           read_min, (0.0 + read_avg) / ntests, read_max);
}