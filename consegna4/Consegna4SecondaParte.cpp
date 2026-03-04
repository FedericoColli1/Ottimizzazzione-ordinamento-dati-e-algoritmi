#include <fstream>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
using namespace std;

#define INFTY 1000000

int details = 0;
int graph = 0;

/// file di output per grafo
ofstream output_graph;
int n_operazione = 0; /// contatore di operazioni per visualizzare i vari step

int ct_visit = 0; // contatore durante visita

//////////////////////////////////////////////////
/// Definizione della struttura dati lista
//////////////////////////////////////////////////

/// struct per il nodo della lista
typedef struct node {
    int val; /// prossimo nodo
    float w; /// peso dell'arco
    struct node *next;
} node_t;

/// struct per la lista
typedef struct list {
    node *head;
} list_t;

//////////////////////////////////////////////////
/// Fine Definizione della struttura dati lista
//////////////////////////////////////////////////

//////////////////////////////////////////////////
/// Definizione della struttura dati grafo
//////////////////////////////////////////////////

int *V;          // elenco dei nodi del grafo
int *V_visitato; // nodo visitato?
int *V_prev;     // nodo precedente dalla visita
float *V_dist;   // distanza da sorgente

// list_t* E;  /// array con le liste di adiacenza per ogni nodo
list_t **E; /// array di puntatori a le liste di adiacenza per ogni nodo
int n_nodi;

//////////////////////////////////////////////////
/// Fine Definizione della struttura dati grafo
//////////////////////////////////////////////////

/// Questo e' un modo per stampare l'indirizzo node relativamente ad un altro di riferimento.
/// Permette di ottenere offset di piccola dimensione per essere facilmente visualizzati
/// Nota: il metodo non e' robusto e potrebbe avere comportamenti indesiderati su architetture diverse
/// L'alternativa corretta' e' utilizzare %p di printf: es. printf("%p\n",(void*) node);
/// con lo svantaggio di avere interi a 64 bit poco leggibili

list_t *global_ptr_ref = NULL; /// usato per memorizzare il puntatore alla prima lista allocata

int get_address(void *node) {
    return (int)((long)node - (long)global_ptr_ref);
}

void node_print(int n) {

    /// calcolo massima distanza (eccetto infinito)
    float max_d = 0;
    for (int i = 0; i < n_nodi; i++)
        if (max_d < V_dist[i] && V_dist[i] < INFTY)
            max_d = V_dist[i];

    output_graph << "node_" << n << "_" << n_operazione << endl;
    output_graph << "[ shape = oval; ";

    if (V_visitato[n] == 1)
        output_graph << "penwidth = 4; ";

    float col = V_dist[n] / max_d; /// distanza in scala 0..1
    output_graph << "fillcolor = \"0.0 0.0 inf" << "\"; style=filled; ";
    if (V_dist[n] < INFTY)
        output_graph << "label = "
                     << "\"Idx: " << n << ", dist: " << V_dist[n] << "\" ];\n";
    else
        output_graph << "label = "
                     << "\"Idx: " << n << ", dist: INF\" ];\n";

    node_t *elem = E[n]->head;
    while (elem != NULL) { /// disegno arco
        output_graph << "node_" << n << "_" << n_operazione << " -> ";
        output_graph << "node_" << elem->val << "_" << n_operazione << " [ label=\"" << elem->w << "\", len=" << elem->w / 100 * 10 << " ]\n";
        elem = elem->next;
    }

    if (V_prev[n] != -1) { // se c'e' un nodo precedente visitato -> disegno arco

        float len = 1;
        output_graph << "node_" << n << "_" << n_operazione << " -> ";
        output_graph << "node_" << V_prev[n] << "_" << n_operazione << " [ color=blue, penwidth=5, len=" << len / 100 * 10 << " ]\n";
    }
}

void graph_print() {
    for (int i = 0; i < n_nodi; i++)
        node_print(i);
    n_operazione++;
}

void list_print(list_t *l) {
    printf("Stampa lista\n");

    if (l->head == NULL) {
        printf("Lista vuota\n");
    } else {
        node_t *current = l->head;

        while (current != NULL) {
            if (!details)
                printf("%d w:%f, ", current->val, current->w);
            else { /// stampa completa
                if (current->next == NULL)
                    printf("allocato in %d [Val: %d, W: %f, Next: NULL]\n",
                           get_address(current),
                           current->val,
                           current->w);
                else
                    printf("allocato in %d [Val: %d, W: %f, Next: %d]\n",
                           get_address(current),
                           current->val,
                           current->w,
                           get_address(current->next));
            }
            current = current->next;
        }
        printf("\n");
    }
}

list_t *list_new(void) {
    list_t *l = new list;
    if (details) {
        printf("Lista creata\n");
    }

    l->head = NULL; //// perche' non e' l.head ?
    if (details) {
        printf("Imposto a NULL head\n");
    }

    return l;
}

void list_insert_front(list_t *l, int elem, float w) {
    /// inserisce un elemento all'inizio della lista
    node_t *new_node = new node_t;
    new_node->next = NULL;

    new_node->val = elem;
    new_node->w = w;

    new_node->next = l->head;

    l->head = new_node;
}

void print_array(int *A, int dim) {
    for (int j = 0; j < dim; j++) {
        printf("%d ", A[j]);
    }
    printf("\n");
}

void shortest_path(int n) {
    V_dist[n] = 0;
    for (int j = 0; j < n_nodi - 1; ++j) {
        for (int i = 0; i < n_nodi; ++i) {
            node_t *elem = E[i]->head;
            while (elem != NULL) {

                int v = elem->val; /// arco u --> v

                /// alt ← dist[u] + Graph.Edges(u, v)
                float alt = V_dist[i] + elem->w; /// costo per arrivare al nuovo nodo passando per u
                if (alt < V_dist[v]) {           // il percorso sorgente ---> u --> v migliora il percorso attuale sorgente --> v
                    V_dist[v] = alt;
                    V_prev[v] = i;
                }
                elem = elem->next;
            }
        }
    }
    
    graph_print();

    for (int i = 0; i < n_nodi; ++i) {
        node_t *elem = E[i]->head;
        while (elem != NULL) {
            int v = elem->val; /// arco u --> v
            
            /// alt ← dist[u] + Graph.Edges(u, v)
            float alt = V_dist[i] + elem->w; /// costo per arrivare al nuovo nodo passando per u
            if (alt < V_dist[v]) {           // il percorso sorgente ---> u --> v migliora il percorso attuale sorgente --> v
                cout << "Il grafo contiene un ciclo a peso negativo" << endl;
                return;
            }
            elem = elem->next;
            
        }
    }
    cout << "Le distanze dai vertici di origine sono:" << endl;
    for (int i = 0; i < n_nodi; ++i) {
        cout << "Vertice " << i << " -> Distanza: " << V_dist[i] << endl;
    }
    
    for (int i = 0; i < n_nodi; i++) {
        printf("Sono il nodo di indice %d nell'array\n", i);
        printf("Il valore del nodo e' %d\n", V[i]);
        printf("La lista di adiacenza e'\n");
        list_print(E[i]);
    }
}

int parse_cmd(int argc, char **argv) {
    /// controllo argomenti
    int ok_parse = 0;
    for (int i = 1; i < argc; i++) {
        if (argv[i][1] == 'v') {
            details = 1;
            ok_parse = 1;
        }
        if (argv[i][1] == 'g') {
            graph = 1;
            ok_parse = 1;
        }
    }

    if (argc > 1 && !ok_parse) {
        printf("Usage: %s [Options]\n", argv[0]);
        printf("Options:\n");
        printf("  -verbose: Abilita stampe durante l'esecuzione dell'algoritmo\n");
        printf("  -graph: creazione file di dot con il grafo dell'esecuzione (forza d=1 t=1)\n");
        return 1;
    }

    return 0;
}

void GrafoTuttoPositivo(int peso,int w_max){
    int partenza = 0;
    int arrivo = n_nodi - 1;
    for (int i = 0; i < n_nodi; i++) {
        if (i<n_nodi-1)
        {
            /// arco costoso
            list_insert_front(E[i], arrivo, w_max - 2 * i);
        }
        else{
            /// arco da arrivo a partenza
            list_insert_front(E[i], partenza, w_max - 2 * i);
            for (int k = 1; k < peso; k++)
            {
                list_insert_front(E[i-1], partenza , k);
            }
        }
        /// arco pesati da confrontare
        if (i > 0){
            for (int k = 1; k < peso; k++)
            {
                list_insert_front(E[i-1], i , k);
            }
        }
    }
}

void GrafoArcoNegativo(int peso,int w_max){
    int partenza = 0;
    int arrivo = n_nodi - 1;
    int pesoNegativo;
    cout<<"Inserisci peso negativo"<<endl;
    cin>>pesoNegativo;
    for (int i = 0; i < n_nodi; i++) {
        if (i<n_nodi-1)
        {
            /// arco costoso
            list_insert_front(E[i], arrivo, w_max - 2 * i);
        }
        else{
            /// arco da arrivo a partenza
            list_insert_front(E[i], partenza, w_max - 2 * i);
            for (int k = 1; k < peso; k++)
            {
                list_insert_front(E[i-1], partenza , k);
            }
        }
        /// arco pesati da confrontare
        if (i > 0){
            for (int k = 1; k < peso; k++)
            {
                list_insert_front(E[i-1], i , k);
            }
        }
    }
    list_insert_front(E[n_nodi/2], n_nodi/2+1 , pesoNegativo);
}

void GrafoCicloNegativo(int peso,int w_max){
    int partenza = 0;
    int arrivo = n_nodi - 1;
    for (int i = 0; i < n_nodi; i++) {
        if (i<n_nodi-1)
        {
            /// arco costoso
            list_insert_front(E[i], arrivo, w_max - 2 * i);
        }
        else{
            /// arco da arrivo a partenza
            list_insert_front(E[i], partenza, w_max - 2 * i);
            for (int k = 1; k < peso; k++)
            {
                list_insert_front(E[i-1], partenza , k);
            }
        }
        /// arco pesati da confrontare
        if (i > 0){
            for (int k = 1; k < peso; k++)
            {
                list_insert_front(E[i-1], i , k);
            }
        }
    }
    //Ciclo Negativo nel grafo
    for (int i = 4; i < 9; i++) {
        list_insert_front(E[i-1], i , -10);
    }
    list_insert_front(E[8], 4 , -10);
}

int main(int argc, char **argv) {

    if (parse_cmd(argc, argv))
        return 1;

    if (graph) {
        output_graph.open("graph.dot");
        /// preparo header
        output_graph << "digraph g" << endl;
        output_graph << "{ " << endl;
        output_graph << "node [shape=none]" << endl;
        output_graph << "rankdir=\"LR\"" << endl;
    }

    n_nodi = 10;

    //// init nodi
    V = new int[n_nodi];
    V_visitato = new int[n_nodi];
    V_prev = new int[n_nodi];
    V_dist = new float[n_nodi];

    //// init archi
    E = new list_t *[n_nodi];

    // costruzione grafo
    for (int i = 0; i < n_nodi; i++) {
        V[i] = 2 * i;
        V_visitato[i] = 0; // flag = non visitato
        V_prev[i] = -1;    // non c'e' precedente
        V_dist[i] = INFTY; // infinito

        E[i] = list_new();

        if (i == 0)
            global_ptr_ref = E[i];
    }

    int w_max = 100;
    int peso;
    int scelta;
    cout<<"Scegli una delle tre opzioni:\n 0)Grafo con archi tutti positivi \n 1)Grafo con arco singolo negativo \n 2) Grafo con ciclo negativo"<<endl;
    cin>>scelta;
    cout<<"Numero di archi tra i nodi"<<endl;
    cin>>peso;

    switch (scelta)
    {
    case 1:
        //GRAFO CON ARCO NEGATIVO SENZA CICLI NEGATIVI
        GrafoArcoNegativo(peso,w_max);
        break;
    case 2:
        //GRAFO CON CICLO NEGATIVO
        GrafoCicloNegativo(peso,w_max);
        break;
    default:
        //GRAFO CON PESI TUTTI POSITIVI
        GrafoTuttoPositivo(peso,w_max);
        break;
    }

    graph_print();

    int partenza;
    cout<<"Da che nodo vuoi iniziare?"<<endl;
    cin>>partenza;
    system("cls");
    shortest_path(partenza);

    if (graph) {
        /// preparo footer e chiudo file
        output_graph << "}" << endl;
        output_graph.close();
    }

    return 0;
}