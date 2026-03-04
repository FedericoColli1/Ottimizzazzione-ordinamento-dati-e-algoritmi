#include <fstream>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

using namespace std;

// Gruppo di lavoro Bartolacelli, Ciervo, Colli
// compilazione: g++ lezione24.cpp

int **M;

int is_match(char temp1, char temp2) {
    if ((temp1 == temp2) ||
        ((temp1 >= 'a' && temp1 <= 'z') &&
         (temp2 >= 'a' && temp2 <= 'z')))
        //  &&
        //     (temp1 < 'a' || temp1 > 'z') &&
        //     (temp2 < 'a' || temp2 > 'z'))
        return 1;
    return 0;
}

int fscore(char temp1, char temp2) {
    if (temp1 == temp2) {       // match
        if (temp1 == '(' ||         // Struttura
            temp1 == ')' ||
            temp1 == '[' ||
            temp1 == ']' ||
            temp1 == '{' ||
            temp1 == '}' ||
            temp1 == ';')
            return 10;
        return 3;
    }
    else {              // Controllo maiuscole/minuscole
        if(temp1 >= 'a' && temp1 <= 'z')   
            temp1 -= abs('A' - 'a');        
            
        if (temp2 >= 'a' && temp2 <= 'z')   
            temp2 -= abs('A' - 'a');        
        if (temp1 == temp2)
            return 3;
        
        
        return 0;                           // Mismatch o Indel
    }
}

string leggiFile(string nomeFile)
{
        ifstream myInput(nomeFile);
        if(!myInput.is_open()) {
            cout << "File non trovato!\n";
            return 0;
        }   
        cout << "File: " << nomeFile << " aperto!\n";
        
        string Testo;
        char ch;
        while (myInput.get(ch)) {
            if(ch != 10) // Elimino gli "a capo"
                Testo += ch;
            else Testo += ' ';
        }
        return Testo;
}

void allinea() {
    string stringa1 = leggiFile("confronto1.txt");          // file prof 
    string stringa2 = leggiFile("confronto2.txt");          // file consegna2.cpp
    char *temp1 = stringa1.data();
    char *temp2 = stringa2.data();

    const int s1 = strlen(temp1);
    const int s2 = strlen(temp2);

    char *str1;
    char *str2;

    str1 = new char[s1];
    str2 = new char[s2];

    int i;

    int costo_match = 1;
    int costo_mismatch = -1;
    int costo_indel = -2;

    for (i = 0; i <= s1; i++) {
        str1[i] = temp1[i];
    }
    for (i = 0; i <= s2; i++) {
        str2[i] = temp2[i];
    }

    M = new int *[s1 + 1];
    for (i = 0; i < s1 + 1; i++)
        M[i] = new int[s2 + 1];

    for (int i = 0; i < s1 + 1; i++)
        M[i][0] = 0;
    for (int j = 0; j < s2 + 1; j++)
        M[0][j] = 0;


    // matrice previous
    char **P = new char *[s1 + 1];
    for (i = 0; i < s1 + 1; i++)
        P[i] = new char[s2 + 1];

    /// 0: vengo da i-1 (sopra)
    /// 1: vengo da j-1 (sinistra)
    /// 2: vengo da i-1, j-1 (diag)

    P[0][0] = -1;
    for (int i = 1; i < s1 + 1; i++)
        P[i][0] = 0;
    for (int j = 0; j < s2 + 1; j++)
        P[0][j] = 1;

    int massimo = 0;
    int i_max = 0;
    int j_max = 0;
    for (int i = 1; i < s1 + 1; i++)
        for (int j = 1; j < s2 + 1; j++) {

            /// calcolo costo sottostringa
            int match = 0;
            char temp1 = str1[i - 1];
            char temp2 = str2[j - 1];

            if (str1[i - 1] == str2[j - 1])
                match = 1;
            else {                                  //controllo maiusc/minuscola
                if (temp1 >= 'a' && temp1 <= 'z')   //è minuscola
                    temp1 -= abs('A' - 'a');        //ignoriamo maiusc/minusc
                
                if (temp2 >= 'a' && temp2 <= 'z')   //è minuscola
                    temp2 -= abs('A' - 'a');        //ignoriamo maiusc/minusc
                if (temp1 == temp2)
                    match = 1;
            }

            
            // sottostringa
            if (match) { // match
                         
                if(str1[i-2] == ' ' != str2[j-2] == ' ') //Controllo se uno dei char da cui veniamo è uno spazio
                    if(str1[i-2] == ' ')
                         M[i][j] = max(1 + M[i - 1][j - 1], 1 + M[i][j-1]);
                    else M[i][j] = max(1 + M[i - 1][j - 1], 1 + M[i-1][j]);
                 /// M(i, j) ← 1 + M(i − 1, j − 1)
                else M[i][j] = 1 + M[i - 1][j - 1]; //Match
                if(M[i][j]> massimo) {
                    massimo = M[i][j];
                    i_max = i;
                    j_max = j;
                }
            } 
            else if(temp1 == ' ' || temp2 == ' ') {     // Se almeno uno dei due è vuoto(ma non entrambi perchè abbiamo fatto il controllo del match)
                if(str1[i-1] == ' ')
                    M[i][j] = M[i-1][j];    //Prendiamo il valore da sopra
                else M[i][j] = M[i][j-1];   //Prendiamo il valore da sinistra
            }
            else { // mismatch
                M[i][j] = 0;
            }
        }

    cout << "\nMatrice Costi\n";
    for (int i = 0; i < s1 + 1; i++) {  //STAMPA MATRICE COSTI

        if (i == 0) {   //Stampiamo j
            printf("      ");
            for (int j = 0; j < s2 + 1; j++)
                printf("%2d ", j);
            printf("\n");
        }
        if (i == 0) {   //Stampiamo il carattere j
            printf("         ");
            for (int j = 0; j < s2 + 1; j++)
                printf("%2c ", str2[j]);
            printf("\n");
        }

        printf("%2d %c: ", i, i > 0 ? str1[i - 1] : ' ');
        

        for (int j = 0; j < s2 + 1; j++) {
            printf("%2d ", M[i][j]);
        }
        printf("\n");
    }

    
    i = i_max;
    int j = j_max;

    // ricostruzione sottostringa
    cout << "Longest Common Substring:  ";
    string LCS;
    int counter = 0;
    while (counter < massimo) {
        
        if(M[i][j] - 1 == M[i-1][j-1]) { // Match
            LCS += str1[i-1];
            j--; i--; counter++;
        }
        else if(M[i][j] == M[i-1][j]) {  // Spazio
            // LCS += str1[i-1];
            i--;
        }
        else {
            j--;
        }
    }

    for(counter = massimo-1; counter >= 0; counter--)
        cout << LCS[counter]; 
    printf("\n");
} 

void cambiato() {
    string stringa1 = leggiFile("confronto1.txt");          // file prof 
    string stringa2 = leggiFile("confronto2.txt");          // file consegna2.cpp
    char *temp1 = stringa1.data();
    char *temp2 = stringa2.data();

    const int s1 = strlen(temp1);
    const int s2 = strlen(temp2);

    char *str1;
    char *str2;

    str1 = new char[s1];
    str2 = new char[s2];

    int i;

    int costo_match = 3;        // 10 se ho una parentesi o un ;
    int costo_mismatch = 1;
    int costo_indel = -1;

    for (i = 0; i <= s1; i++) {
        str1[i] = temp1[i];
    }
    for (i = 0; i <= s2; i++) {
        str2[i] = temp2[i];
    }

    // matrice previous
    M = new int *[s1 + 1];
    for (i = 0; i < s1 + 1; i++)
        M[i] = new int[s2 + 1];

    for (int i = 0; i < s1 + 1; i++)
        M[i][0] = costo_indel;
    for (int j = 0; j < s2 + 1; j++)
        M[0][j] = costo_indel;


    // matrice previous
    char **P = new char *[s1 + 1];
    for (i = 0; i < s1 + 1; i++)
        P[i] = new char[s2 + 1];

    /// 0: vengo da i-1 (sopra)
    /// 1: vengo da j-1 (sinistra)
    /// 2: vengo da i-1, j-1 (diag) ED È UN MISMATCH
    /// 3: vengo da i-1, j-1 (diag) E HO UN MATCH 

    // Sfrutto questo nuovo tipo di match per dare un bonus nel caso ci siano più 
    // caratteri di seguito. In questo modo darò priorità al creare sequenze di caratteri
    // rispetto a caratteri singoli isolati.
    // Inoltre possiamo ricreare direttamente i mismatch quando ricostruiamo la sottosequenza.

    P[0][0] = -1;
    for (int i = 1; i < s1 + 1; i++)
        P[i][0] = 0;
    for (int j = 0; j < s2 + 1; j++)
        P[0][j] = 1;


    for (int i = 1; i < s1 + 1; i++)
        for (int j = 1; j < s2 + 1; j++) {

            /// sottosequenza
            int score = fscore(str1[i - 1], str2[j - 1]);

            if (score != 0) { // Match
                M[i][j] = score + M[i - 1][j - 1];  
                
                if(P[i-1][j-1]==3) // Vale solo a partire dalla seconda iterazione
                    M[i][j] +=1;        // Assegno un punto bonus perchè sto scrivendo una sequenza di caratteri
                P[i][j] = 3;

            } else { /// insertion/deletion/mismatch

                int max = M[i - 1][j];
                char corrente = str1[i - 1];
                char precedente = str1[i - 2];

                P[i][j] = 0;
                if ((max < M[i][j - 1]) || (max == M[i][j - 1] && str2[j-1] == ' ')) {
                    max = M[i][j - 1];
                    P[i][j] = 1;
                    char corrente = str2[j - 1];
                    char precedente = str2[j - 2];
                }
                costo_indel = -1;

                if (corrente == precedente && corrente == ' ')
                    costo_indel = 0;

                if(max < M[i-1][j-1] + costo_mismatch) { // Posso anche decidere di tenermi il mismatch
                    M[i][j] = M[i - 1][j - 1] + costo_mismatch;
                    P[i][j] = 2;
                }
                else M[i][j] = max + costo_indel;
            }


            /* /// sottosequenza
            if (score != 0) { // match
                         /// M(i, j) ← 1 + M(i − 1, j − 1)
                M[i][j] = 1 + M[i - 1][j - 1];
            } else { // mismatch
                // M(i, j) ← max(M(i − 1, j), M(i, j − 1))
                int max = M[i - 1][j];
                if (max < M[i][j - 1])
                    max = M[i][j - 1];
                M[i][j] = max;
            } */

        }

    cout << "\nMatrice Costi\n";
    for (int i = 0; i < s1 + 1; i++) {  //STAMPA MATRICE COSTI

        if (i == 0) {   //Stampiamo j
            printf("      ");
            for (int j = 0; j < s2 + 1; j++)
                printf("%2d ", j);
            printf("\n");
        }
        if (i == 0) {   //Stampiamo il carattere j
            printf("         ");
            for (int j = 0; j < s2 + 1; j++)
                printf("%2c ", str2[j]);
            printf("\n");
        }

        printf("%2d %c: ", i, i > 0 ? str1[i - 1] : ' ');
        

        for (int j = 0; j < s2 + 1; j++) {
            printf("%2d ", M[i][j]);
        }
        printf("\n");
    }

    cout << "\nMatrice Previous\n";
    for (int i = 0; i < s1 + 1; i++) {  //STAMPA MATRICE PREVIOUS

        if (i == 0) {   //Stampiamo prima il j poi il carattere associato
            printf("      ");
            for (int j = 0; j < s2 + 1; j++)
                printf("%2d ", j);
            printf("\n");
            
            printf("         ");
            for (int j = 0; j < s2 + 1; j++)
                printf("%2c ", str2[j]);
            printf("\n");
        }

        printf("%2d %c: ", i, i > 0 ? str1[i - 1] : ' ');
        

        for (int j = 0; j < s2 + 1; j++) {
            printf("%2d ", P[i][j]);
        }
        printf("\n");
    }

    
    i = s1 ;
    int j = s2;
    int lenght = 0;
    cout <<  str1[i-1] << endl;

    // ricostruzione sottosequenza
    string vecchiaStringa;
    string nuovaStringa;
    while (i > 0 || j > 0) {
        // printf("posizione: %d %d\n", i, j);
        if (P[i][j] == 3) {                     // Match
            vecchiaStringa += '_';
            nuovaStringa += '_';
            i--;
            j--;
            lenght++;
        }
        else if(P[i][j] == 2) {                 // Mismatch
            vecchiaStringa += str1[i - 1];
            nuovaStringa += str2[j - 1];
            i--;
            j--;  
            lenght++;      
        } 
        else {                                  // Indel
            if (P[i][j] == 0) {                 // Vengo da sopra
                vecchiaStringa += str1[i - 1];
                nuovaStringa += '*';
                i--;
                lenght++;
            }
            else{
                vecchiaStringa += '*';
                nuovaStringa += str2[j - 1];
                j--;
                lenght++;
            }
        }
    }
    for (i = lenght; i >= 0; i--)
        cout << vecchiaStringa[i];
    printf("\n");
    for (i = lenght; i >= 0; i--)
        cout << nuovaStringa[i] ;
    printf("\n");

    
}


int main(int argc, char **argv) {
    // Consegna 6
    // Adattare il codice visto a lezione per l'allineamento di sequenze di caratteri per creare un confronto (basato su carattere) di due codici sorgenti. 
    // L'obiettivo è di trovare:
    // 1) i pezzi di codice più inalterato (ricerca longest common substring), con eventuale tolleranza per variazioni del nome delle variabili.
    // 2) le parti di codice cambiato, dando priorità alla struttura mantenuta (quindi parentesi e punto e virgola)

    // allinea();           // Parte 1
    
    cambiato();          // Parte 2

    return 0;
}
