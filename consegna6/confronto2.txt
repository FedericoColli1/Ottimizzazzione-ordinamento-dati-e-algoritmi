//gruppo Andrea Ciervo, Federico Colli, Mathias Bartolacelli

#include <fstream>
#include <iostream>
#include <time.h>
#include <math.h>
using namespace std;

int graph = 1;
int max_nodes = 30;  //numero di nodi + 1(la radice è inizializzata nel main)
int n_nodes = 0;

/// file di output per grafo
ofstream output_graph;
int n_operazione = 0; /// contatore di operazioni per visualizzare i vari step

/// struct per il nodo dell'albero
typedef struct node {
    int val;
    struct node *L;
    struct node *R;
} node_t;

node_t *global_ptr_ref = NULL; /// usato per memorizzare il puntatore alla prima lista allocata

int get_address(void *node) {
    if (node == NULL)
        return 0;
    return static_cast<int>(reinterpret_cast<intptr_t>(node) - reinterpret_cast<intptr_t>(global_ptr_ref));
}


/// funzioni per stampa albero
void print_node_code(node_t *n) {
    output_graph << "node_" << get_address(n) << "_" << n_operazione;
}

void node_print_graph(node_t *n) {

    print_node_code(n);
    output_graph << "\n[label=<\n<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\" CELLPADDING=\"4\" >\n<TR> <TD CELLPADDING=\"3\" BORDER=\"0\"  ALIGN=\"LEFT\" bgcolor=\"#f0f0f0\" PORT=\"id\">";
    output_graph << get_address(n) << "</TD> </TR><TR>\n<TD PORT=\"val\" bgcolor=\"#a0FFa0\">";
    output_graph << n->val << "</TD>\n <TD PORT=\"L\" ";
    if (n->L == NULL)
        output_graph << "bgcolor=\"#808080\"> NULL";
    else
        output_graph << "> " << get_address(n->L);
    output_graph << "</TD>\n <TD PORT=\"R\" ";
    if (n->R == NULL)
        output_graph << "bgcolor=\"#808080\"> NULL";
    else
        output_graph << "> " << get_address(n->R);
    output_graph << "</TD>\n</TR></TABLE>>];\n";

    /// visualizzazione figli sullo stesso piano
    if (n->L != NULL && n->R != NULL) {
        output_graph << "rank = same; ";
        print_node_code(n);
        output_graph << ";";
        print_node_code(n->L);
        output_graph << ";\n";
    }

    // mostro archi uscenti

    if (n->L != NULL) { /// disegno arco left
        print_node_code(n);
        output_graph << ":L:c -> ";
        print_node_code(n->L);
        output_graph << ":id ;\n";
    }

    if (n->R != NULL) { /// disegno arco R
        print_node_code(n);
        output_graph << ":R:c -> ";
        print_node_code(n->R);
        output_graph << ":id ;\n";
    }
}

void tree_print_rec_graph(node_t *n) {
    if (n != NULL) {
        node_print_graph(n);
        tree_print_rec_graph(n->L);
        tree_print_rec_graph(n->R);
    }
}

void tree_print_graph(node_t *n) {
    /// stampa ricorsiva del nodo
    tree_print_rec_graph(n);
    n_operazione++;
}

void node_print(node_t *n) {
    if (n == NULL)
        printf("Puntatore vuoto\n");
    else
        printf("allocato in %d [Val: %d, L: %d, R: %d]\n",
               get_address(n),
               n->val,
               get_address(n->R),
               get_address(n->L));
}

void In_Order(node* n){
    if(n!=NULL){
        In_Order(n->L);
        cout<<n->val<<endl;
        In_Order(n->R);
    }
}

// funzioni per creare un albero random in O(n log(n))
node_t *node_new(int elem) { /// crea nuovo nodo
    node_t *t = new node_t;
    while(get_address(t) < 0) {
        t = new node_t;
    };

    t->val = elem;
    t->L = NULL;
    t->R = NULL;

    return t;
}

/////////CODICI AGGIUNTI/////////////
void creaAlberoRandom(node* &nods) {
    int dir; //valore che determina se vado a destra o a sinistra
    
    //partendo ogni volta dalla radice scendo fino a trovare un nodo vuoto e vi inserisco un valore random tra 0 e 99
    while(n_nodes < max_nodes) {
        dir = rand()%2;
        if(dir == 0) {
            if(nods->L == NULL) {
                nods->L = node_new(rand()%100);
                n_nodes++;
                cout<< "Creato nodo con indirizzo: " << get_address(nods->L)<<endl;
                nods = global_ptr_ref;
            }
            else nods = nods->L;
        } 
        else {
            if (nods->R == NULL) {
                nods->R = node_new(rand()%100);
                n_nodes++;
                cout<< "Creato nodo con indirizzo: " << get_address(nods->R)<<endl;
                nods = global_ptr_ref;

            }
            else nods = nods->R;
        }
    }
}

//codici per verificare se l'albero è bilanciato 
int height(node* node)
{
    //funzione che trova l'altezza di un albero o sottoalbero
    if (node == NULL) return 0;  //se il nodo in cui mi trovo è NULL significa che sono arrivato in fondo ad una foglia
    return max(height(node->L), height(node->R)) + 1; //aggiungo 1 all'altezza del ramo ogni volta che risalgo da un nodo e restituisco
                                                      //il ramo più lungo tra i due in cui si divide il nodo
}

bool isBalanced(node* node) {
    if(node == NULL) 
        return true;

    if(isBalanced(node->L) &&
       isBalanced(node->R) &&   //visito tutti i rami dell'albero
       abs(height(node->L)-height(node->R)) <= 1) //se i rami a destra e quelli a sinistra hanno differenza in altezza al massimo di 1 l'albero è bilanciato
            return true;

    return false; //lo raggiungiamo solo se l'albero non è bilanciato
}


//algoritmo per valutare se un albero è contenuto in un altro
bool control(node* A, node* B) {
    if(B == NULL) return true;      //se il nodo B è NULL ho superato una foglia che era valida quindi, per il momento, l'albero corrisponde
    if(A == NULL) return false;     //se, dopo il controllo precedente, A è NULL, significa che l'albero B ha un nodo che non è presente
                                    //nell'albero A e quindi questo candidato è da scartare
    
    return A->val == B->val && control(A->L, B->L) && control(A->R, B->R);  //se i valori corrispondono e la struttura dei due alberi è uguale
                                                                            //abbiamo confermato che l'albero B è sottoalbero dell'albero A
}

bool isContained(node* A, node* B) {
    //funzione che visita tutto l'albero
    if(A==NULL) return false;   
    if(A->val == B->val && control(A, B)) return true;  //se il valore nel nodo A è uguale al valore nel nodo B ho un possibile candidato
                                                        //quindi procedo con il controllo
    return isContained(A->L, B) || isContained(A->R, B);//controllo sia il sotto albero di destra che quello di sinistra

}



int main() {
    srand((unsigned)time(NULL));

    if (graph) {
            output_graph.open("graph.dot");
            /// preparo header
            output_graph << "digraph g" << endl;
            output_graph << "{ " << endl;
            output_graph << "node [shape=none]" << endl;
            output_graph << "rankdir=\"TB\"" << endl;
            ;
            output_graph << "edge[tailclip=false,arrowtail=dot];" << endl;
        }

    node* radice = node_new(rand()%100);
    global_ptr_ref = radice;

    /////////////////PROVA 1/////////////////
    //creaAlberoRandom(radice);

    /////////////////PROVA 2/////////////////
    node* A = node_new(1);
    A->L = node_new(2);
    A->R = node_new(3);

    A->L->L = node_new(4);
    A->L->R = node_new(5);
    A->R->L = node_new(6);
    A->R->R = node_new(7);

    A->L->L->L = node_new(8);
    A->L->L->R = node_new(9);
    A->L->R->L = node_new(10);
    A->L->R->R = node_new(11);
    A->R->L->L = node_new(12);
    A->R->L->R = node_new(13);
    A->R->R->L = node_new(14);
    A->R->R->R = node_new(15);

    A->L->L->L->L = node_new(16);
    A->L->L->L->R = node_new(17);
    A->L->L->R->L = node_new(18);
    A->L->L->R->R = node_new(19);
    A->L->R->L->L = node_new(20);
    A->L->R->L->R = node_new(21);
    A->L->R->R->L = node_new(22);
    A->L->R->R->R = node_new(23);
    A->R->L->L->L = node_new(24);
    A->R->L->L->R = node_new(25);
    A->R->L->R->L = node_new(26);
    A->R->L->R->R = node_new(27);
    A->R->R->L->L = node_new(28);
    A->R->R->L->R = node_new(29);
    A->R->R->R->L = node_new(30);
    A->R->R->R->R = node_new(31);
    
    node* B = node_new(1);
    B->L = node_new(2);
    B->L->L = node_new(4);    
    B->L->L->L = node_new(8);
    B->R = node_new(3);
    B->R->R = node_new(7);
    B->R->R->R = node_new(15);
    B->R->R->R->R = node_new(31);
    B->R->R->R->R->R = node_new(31);

    

    if (graph) {
            tree_print_graph(radice);
            /// preparo footer e chiudo file
            output_graph << "}" << endl;
            output_graph.close();
            cout << " File graph.dot scritto" << endl
                << "Creare il grafo con: dot graph.dot -Tpdf -o graph.pdf" << endl;
        }

    //cout<< "L'albero e bilanciato? " << isBalanced(radice)<<endl;
 
    cout<< "L'albero B e contenuto in A? " << isContained(A, B);

    return 0;
}
