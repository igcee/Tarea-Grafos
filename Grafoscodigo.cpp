#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class NodoVertice;

// arista es nodo de la lista de ady de un vertice

class NodoArista {
private:
    NodoVertice *destino;
    int peso;
    NodoArista *siguiente;

    friend class NodoVertice;
    friend class Grafo;
public:
    NodoArista(NodoVertice *d, int p) {
        destino = d;
        peso = p;
        siguiente = NULL;
    }
};

// 
// vertice es ciudad + su lista de aristas (osea carreteras)

class NodoVertice {
private:
    string codigo;
    string nombre;
    int indice; // pos de vertice
    NodoArista *aristas;// primero de la lista de ady
    NodoVertice *siguiente; // siguiente vertice del grafo
    //para puntos de articulacion
    bool visitado;
    int num;
    int bajo;
    NodoVertice *padre;
    int hijos;
    friend class Grafo;
public:
    NodoVertice(string c, string n, int i) {
    	// vertice tiene codigo (A,B,C,D) y nombre (vetTibas, vetCartago, vetLimon, vetTurribalba)
        codigo = c;
        nombre = n;
        indice = i;
        aristas = NULL;
        siguiente = NULL;
        visitado = false;
        num = 0;
        bajo = 0;
        padre = NULL;
        hijos = 0;
    }

    bool existeArista(NodoVertice *d) {
        NodoArista *aux = aristas;
        while (aux != NULL) {
            if (aux->destino == d){
            	return true;
			}
            aux = aux->siguiente;
        }
        return false;
    }

    // inserta al final para q quede en orden. Igual no es como q importe, pero si luego quisiera hacerle un print al grafo o algo
    // x el estilo, quedaria bien bonito
    void insertarArista(NodoVertice *d, int p) {
        NodoArista *nuevo = new NodoArista(d, p);
        if (aristas == NULL) {
            aristas = nuevo;
        } 
		else {
            NodoArista *aux = aristas;
            while (aux->siguiente != NULL){
            	aux = aux->siguiente;
			}
            aux->siguiente = nuevo;
        }
    }
};


//COLA PARA ANCHURA
class NodoCola {
private:
    NodoVertice *vertice;
    string codigo;
    NodoCola *siguiente;
    friend class Cola;
public:
    NodoCola(NodoVertice *v, string c) {
        vertice = v;
        codigo = c;
        siguiente = NULL;
    }
};

//FIFO
class Cola {
private:
    NodoCola *frente;
    NodoCola *final;
public:
    Cola() {
        frente = NULL;
        final = NULL;
    }

    bool vacia() {
        return frente == NULL;
    }

    void encolar(NodoVertice *v, string codigo) {
        NodoCola *nuevo = new NodoCola(v, codigo);
        if (vacia()) {
            frente = nuevo;
        } else {
            final->siguiente = nuevo;
        }
        final = nuevo;
    }

    NodoVertice *desencolar() {
        if (vacia())
            return NULL;
        NodoCola *aux = frente;
        NodoVertice *v = aux->vertice;
        frente = frente->siguiente;
        if (frente == NULL)
            final = NULL;
        delete aux;
        return v;
    }

    //devuelve la cola como texto, del frente al final
    string mostrar() {
        if (vacia())
            return "(vacia)";
        string texto = "";
        NodoCola *aux = frente;
        while (aux != NULL) {
            texto += aux->codigo + " ";
            aux = aux->siguiente;
        }
        return texto;
    }
};


//PILA PARA PROFUNDIDAD
class NodoPila {
private:
    NodoVertice *vertice;
    string codigo;
    NodoPila *siguiente;
    friend class Pila;
public:
    NodoPila(NodoVertice *v, string c) {
        vertice = v;
        codigo = c;
        siguiente = NULL;
    }
};

//LIFO
class Pila {
private:
    NodoPila *tope;
public:
    Pila() {
        tope = NULL;
    }

    bool vacia() {
        return tope == NULL;
    }

    void apilar(NodoVertice *v, string codigo) {
        NodoPila *nuevo = new NodoPila(v, codigo);
        nuevo->siguiente = tope;
        tope = nuevo;
    }

    NodoVertice *desapilar() {
        if (vacia())
            return NULL;
        NodoPila *aux = tope;
        NodoVertice *v = aux->vertice;
        tope = tope->siguiente;
        delete aux;
        return v;
    }

    //ver quien esta en el tope sin sacarlo
    NodoVertice *verTope() {
        if (vacia())
            return NULL;
        return tope->vertice;
    }

    //devuelve la pila como texto
    string mostrar() {
        if (vacia())
            return "(vacia)";
        string texto = "";
        NodoPila *aux = tope;
        while (aux != NULL) {
            texto = aux->codigo + " " + texto;
            aux = aux->siguiente;
        }
        return texto;
    }
};

// lista de vertices, cada uno con lista de ady
class Grafo {
private:
    NodoVertice *primero;
    int cantidad;
    
    NodoVertice *buscarVertice(string codigo) {
        NodoVertice *aux = primero;
        while (aux != NULL) {
            if (aux->codigo == codigo){
            	return aux;
			}

            aux = aux->siguiente;
        }
        return NULL;
    }

	// para djistra
    bool tieneNoResuelto(NodoVertice *u, bool *resuelto) {
        NodoArista *a = u->aristas;
        while (a != NULL) {
            if (!resuelto[a->destino->indice]){
            	return true;
			}

            a = a->siguiente;
        }
        return false;
    }

    bool insertarVertice(string codigo, string nombre) {
        if (buscarVertice(codigo) != NULL)
            return false; // si ese cod ya existe (IGUAL en teoria no deberia de pasar pero bueno)
        NodoVertice *nuevo = new NodoVertice(codigo, nombre, cantidad);
        if (primero == NULL) {
            primero = nuevo;
        } 
		else {
            NodoVertice *aux = primero;
            while (aux->siguiente != NULL){
                    aux = aux->siguiente;
			}

            aux->siguiente = nuevo;
        }
        cantidad++;
        return true;
    }

    // hice q carreteras se muestren en vertice de origen Y destino
    bool insertarCarretera(string origen, string destino, int peso) {
        NodoVertice *vo = buscarVertice(origen);
        NodoVertice *vd = buscarVertice(destino);
        if (vo == NULL or vd == NULL or vo == vd){
        	return false;
		}
		

        if (vo->existeArista(vd)){
        	return false;// carretera repetida
		}

        vo->insertarArista(vd, peso);
        vd->insertarArista(vo, peso);
        return true;
    }
    //puntos articulacion
    void reiniciarVisitas() {
        NodoVertice *v = primero;
        while (v != NULL) {
            v->visitado = false;
            v->num = 0;
            v->bajo = 0;
            v->padre = NULL;
            v->hijos = 0;
            v = v->siguiente;
        }
    }

    //profundidad recursiva
    void profundidadArticulacion(NodoVertice *v, int &contador, string &preorden, string &arbol, string &retroceso) {
        v->visitado = true;
        contador++;
        v->num = contador;
        v->bajo = v->num;
        preorden += v->codigo + " ";

        NodoArista *a = v->aristas;
        while (a != NULL) {
            NodoVertice *w = a->destino;
            if (!w->visitado) {
                //arista del arbol
                w->padre = v;
                v->hijos++;
                arbol += "  " + v->codigo + " - " + w->codigo + "\n";
                profundidadArticulacion(w, contador, preorden, arbol, retroceso);
                if (w->bajo < v->bajo){
                	v->bajo = w->bajo;
				}

            } 
			else if (w != v->padre and w->num < v->num) {
                retroceso += "  " + v->codigo + " - " + w->codigo + "\n";
                if (w->num < v->bajo){
                    v->bajo = w->num;
				}

            }
            a = a->siguiente;
        }
    }

public:
    Grafo() { 
		primero = NULL; 
		cantidad = 0;
	}

    // A;VetTibas
    bool cargarCiudades(string nombreArchivo) {
        ifstream archivo(nombreArchivo.c_str());
        if (!archivo) {
            cout << "No se pudo abrir " << nombreArchivo << endl;
            return false;
        }
        string codigo, nombre;
        archivo >> ws; // quita basura
        getline(archivo, codigo, ';');
        while (archivo.good()) {
            getline(archivo, nombre);
            if (!insertarVertice(codigo, nombre)){
                cout << "Ciudad repetida, se ignora: " << codigo << endl;	
			}
            archivo >> ws;
            getline(archivo, codigo, ';');
        }
        archivo.close();
        return true;
    }

    
    bool cargarCarreteras(string nombreArchivo) {
        ifstream archivo(nombreArchivo.c_str());
        if (!archivo) {
            cout << "No se pudo abrir " << nombreArchivo << endl;
            return false;
        }
        string origen, destino;
        int peso;
        char c = ' ';
        archivo >> ws; // quita basura
        getline(archivo, origen, ';');
        while (archivo.good()) { // lo q hace .good() es q en el while, lee codigo hasta punto y coma del getline, y cuando se termina (osea ya no hay nada para leer) good() manda false
            peso = 1;
            destino = "";
            // el destino se lee letra x letra: termina en ';' (si trae peso) o en fin de linea (si no)
            archivo.get(c);
            while (archivo.good() and c != ';' and c != '\n') { // fin linea en el csv o salto
                destino = destino + c;
                archivo.get(c);
            }
            if (c == ';')
                archivo >> peso;
            if (!insertarCarretera(origen, destino, peso)){
            	cout << "Carretera invalida o repetida, se ignora: " << origen << "-" << destino << endl;	
			}

            archivo >> ws;
            getline(archivo, origen, ';');
        }
        archivo.close();
        return true;
    }
    
    //genera el archivo PuntosArticulacion.txt
    void puntosArticulacion(string inicio) {
        NodoVertice *raiz = buscarVertice(inicio);
        if (raiz == NULL) {
            cout << "El vertice " << inicio << " no existe" << endl;
            return;
        }
        reiniciarVisitas();
        int contador = 0;
        string preorden = "", arbol = "", retroceso = "";
        profundidadArticulacion(raiz, contador, preorden, arbol, retroceso);

        ofstream archivo("PuntosArticulacion.txt");
        archivo << "PUNTOS DE ARTICULACION - Punto de partida: " << inicio << endl << endl;
        archivo << "Recorrido en preorden: " << preorden << endl << endl;

        archivo << "Arbol de profundidad (aristas del arbol):" << endl;
        archivo << (arbol == "" ? "  (ninguna)\n" : arbol) << endl;

        archivo << "Aristas de retroceso:" << endl;
        archivo << (retroceso == "" ? "  (ninguna)\n" : retroceso) << endl;

        archivo << "Vertice\tNum\tBajo" << endl;
        NodoVertice *v = primero;
        while (v != NULL) {
            if (v->visitado){
               archivo << v->codigo << "\t" << v->num << "\t" << v->bajo << endl;
			}

            else{
                archivo << v->codigo << "\t-\t-\t(no alcanzable desde " << inicio << ")" << endl;        	
			}

            v = v->siguiente;
        }

        archivo << endl << "ANALISIS:" << endl;
        string puntos = "";
        v = primero;
        while (v != NULL) {
            if (v->visitado) {
                if (v == raiz) {
                    archivo << v->codigo << " es la raiz y tiene " << v->hijos << " hijo(s): ";
                    if (v->hijos >= 2) {
                        archivo << "SI es punto de articulacion." << endl;
                        puntos += v->codigo + " ";
                    } else {
                        archivo << "NO es punto de articulacion." << endl;
                    }
                } else {
                    bool esPunto = false;
                    NodoArista *a = v->aristas;
                    while (a != NULL) {
                        NodoVertice *w = a->destino;
                        if (w->padre == v) {
                            archivo << v->codigo << ": hijo " << w->codigo << ", bajo(" << w->codigo
                                    << ")=" << w->bajo << (w->bajo >= v->num ? " >= " : " < ")
                                    << "num(" << v->codigo << ")=" << v->num << endl;
                            if (w->bajo >= v->num)
                                esPunto = true;
                        }
                        a = a->siguiente;
                    }
                    if (v->hijos == 0)
                        archivo << v->codigo << ": es hoja, NO es punto de articulacion." << endl;
                    else if (esPunto) {
                        archivo << "   -> " << v->codigo << " SI es punto de articulacion." << endl;
                        puntos += v->codigo + " ";
                    } else
                        archivo << "   -> " << v->codigo << " NO es punto de articulacion." << endl;
                }
            }
            v = v->siguiente;
        }
        archivo << endl << "Puntos de articulacion: " << (puntos == "" ? "ninguno" : puntos) << endl;
        archivo.close();

        cout << "Puntos de articulacion: " << (puntos == "" ? "ninguno" : puntos) << endl;
        cout << "Detalle guardado en PuntosArticulacion.txt" << endl;
    }
    
    bool prim(string inicio, string archivoSalida) {
        NodoVertice *v0 = buscarVertice(inicio);
        if (v0 == NULL) {
            cout << "No existe la ciudad " << inicio << endl;
            return false;
        }
        int n = cantidad;
        bool *enW = new bool[n]; //saber si indice ya esta en W
        NodoVertice **orden = new NodoVertice*[n]; // W en el orden en que van entrando
        NodoVertice **desde = new NodoVertice*[n];  // desde[i] = vertice desde el que se llego a orden[i]
        int *pesos = new int[n]; // pesos[i] = peso de la arista desde[i]-orden[i]
        int i;
        for (i = 0; i < n; i++){
            enW[i] = false;        	
		}


        int tam = 1; // cuantos hay en W
        orden[0] = v0;
        desde[0] = NULL;
        pesos[0] = 0;
        enW[v0->indice] = true;
        int costo = 0;
        bool hayCandidata = true;

        while (hayCandidata and tam < n) {
            NodoVertice *mejorOrigen = NULL;
            NodoArista *mejor = NULL;
            for (i = 0; i < tam; i++) {
                NodoArista *a = orden[i]->aristas;
                while (a != NULL) {
                    if (!enW[a->destino->indice]) {
                        if (mejor == NULL or a->peso < mejor->peso) {
                            mejor = a;
                            mejorOrigen = orden[i];
                        }
                    }
                    a = a->siguiente;
                }
            }
            if (mejor == NULL) {
                hayCandidata = false; // ninguna arista sale de W
            } 
            
			else {
                orden[tam] = mejor->destino;
                desde[tam] = mejorOrigen;
                pesos[tam] = mejor->peso;
                enW[mejor->destino->indice] = true;
                costo = costo + mejor->peso;
                tam++;
            }
        }

        bool guardado = true;
        ofstream salida(archivoSalida.c_str());
        if (!salida) {
            cout << "No se pudo crear " << archivoSalida << endl;
            guardado = false;
        } 
		else {
            salida << "Arbol de Expansion Minima - Prim" << endl;
            salida << "Punto de partida: " << v0->codigo << endl << endl;
            salida << "W (orden de visita): ";
            for (i = 0; i < tam; i++) {
                if (i > 0){
                	salida << ", ";
				}
                salida << orden[i]->codigo;
            }
            
            salida << endl << endl << "Aristas del AEM:" << endl;
            for (i = 1; i < tam; i++)
                salida << desde[i]->codigo << "-" << orden[i]->codigo << " (" << pesos[i] << ")" << endl;
            salida << endl << "Costo: ";
            if (tam == 1) {
                salida << "0";
            } 
			else {
                for (i = 1; i < tam; i++) {
                    if (i > 1){
                    	salida << "+";
					}
                    salida << pesos[i];
                }
            }
            salida << " = " << costo << endl;
            if (tam < n) {
                salida << endl << "AVISO: el grafo no es conexo. Solo se alcanzaron "<< tam << " de " << n << " ciudades desde " << v0->codigo << "." << endl;
            }
            salida.close();
        }

        if (guardado) {
            cout << "AEM guardado en " << archivoSalida << ". Costo: " << costo << endl;
            if (tam < n){
            	cout << "TEST AVISO: el grafo no es conexo (" << tam << " de " << n << " ciudades)." << endl;
			}
                
        }
        return guardado;
    }

    
    bool kruskal(string archivoSalida) {
        int n = cantidad;
        if (n == 0) {
            cout << "El grafo esta vacio" << endl;
            return false;
        }
        int i, j;


        // contar aristas SIN REPETIR (pq las carreteras estaban guardadas en ambos lados desde antes)
        int m = 0;
        NodoVertice *v = primero;
        while (v != NULL) {
            NodoArista *a = v->aristas;
            while (a != NULL) {
                if (v->indice < a->destino->indice)
                    m++;
                a = a->siguiente;
            }
            v = v->siguiente;
        }

        // guardar en arreglo
        NodoVertice **ori = new NodoVertice*[m];
        NodoVertice **des = new NodoVertice*[m];
        int *pes = new int[m];
        int k = 0;
        v = primero;
        while (v != NULL) {
            NodoArista *a = v->aristas;
            while (a != NULL) {
                if (v->indice < a->destino->indice) {
                    ori[k] = v;
                    des[k] = a->destino;
                    pes[k] = a->peso;
                    k++;
                }
                a = a->siguiente;
            }
            v = v->siguiente;
        }

        // \ordenar de menor a mayor. mueve pos
        int *orden = new int[m];
        for (i = 0; i < m; i++)
            orden[i] = i;
        for (i = 1; i < m; i++) {
            int actual = orden[i];
            j = i - 1;
            while (j >= 0 and pes[orden[j]] > pes[actual]) {
                orden[j + 1] = orden[j];
                j--;
            }
            orden[j + 1] = actual;
        }

        // recorrer en ordenen todos los arreglos q hay
        int *comp = new int[n];
        for (i = 0; i < n; i++)
            comp[i] = i;
        bool *acepta = new bool[m]; // acepta[i] = la arista orden[i] entro al AEM
        int aceptadas = 0;
        int costo = 0;
        for (i = 0; i < m; i++) {
            int e = orden[i];
            int c1 = comp[ori[e]->indice];
            int c2 = comp[des[e]->indice];
            if (c1 != c2) {
                acepta[i] = true;
                aceptadas++;
                costo = costo + pes[e];
                for (j = 0; j < n; j++) {
                    if (comp[j] == c2)
                        comp[j] = c1;
                }
            } 
			else {
                acepta[i] = false; // esto es para ciclo
            }
        }

        // chunches archivo salida
        bool guardado = true;
        ofstream salida(archivoSalida.c_str());
        if (!salida) {
            cout << "No se pudo crear " << archivoSalida << endl;
            guardado = false;
        } 
		else {
            salida << "Arbol de Expansion Minima - Kruskal" << endl << endl;
            salida << "Aristas ordenadas de menor a mayor:" << endl;
            for (i = 0; i < m; i++) {
                int e = orden[i];
                salida << ori[e]->codigo << "-" << des[e]->codigo << " (" << pes[e] << ")  ";
                if (acepta[i]){
                	salida << "acepta" << endl;
				}
                    
                else{
                    salida << "hay ciclo :/" << endl;               	
				}

            }
            salida << endl << "Aristas del AEM:" << endl;
            for (i = 0; i < m; i++) {
                if (acepta[i]) {
                    int e = orden[i];
                    salida << ori[e]->codigo << "-" << des[e]->codigo << " (" << pes[e] << ")" << endl;
                }
            }
            salida << endl << "Costo: ";
            if (aceptadas == 0) {
                salida << "0";
            } 
			else {
                bool primera = true;
                for (i = 0; i < m; i++) {
                    if (acepta[i]) {
                        if (!primera){
                            salida << "+";
						}

                        salida << pes[orden[i]];
                        primera = false;
                    }
                }
            }
            salida << " = " << costo << endl;
            if (aceptadas < n - 1) {
                salida << endl << "AVISO: el grafo no es conexo. Quedaron " << (n - aceptadas) << " componentes" << endl;
            }
            salida.close();
        }

        if (guardado) {
            cout << "AEM guardado en " << archivoSalida << ". Costo: " << costo << endl;
            if (aceptadas < n - 1)
                cout << "AVISO: el grafo no es conexo (" << (n - aceptadas) << " componentes)." << endl; // creo q no hay caso donde esto salga igual??
        }


        return guardado;
    }
    
    bool dijkstra(string inicio, string llegada, string archivoSalida) {
        NodoVertice *verticeInicio = buscarVertice(inicio);
        NodoVertice *verticeLlegada = buscarVertice(llegada);
        if (verticeInicio == NULL) {
            cout << "No existe la ciudad " << inicio << endl;
            return false;
        }
        if (verticeLlegada == NULL) {
            cout << "No existe la ciudad " << llegada << endl;
            return false;
        }
        ofstream salida(archivoSalida.c_str());
        if (!salida) {
            cout << "No se pudo crear " << archivoSalida << endl;
            return false;
        }

        int n = cantidad;
        int i, j;
        bool *resuelto = new bool[n];
        int *distanciaTotal = new int[n]; // distancia total desde el inicio (para cuando tya esta resuelto)
        NodoVertice **ultimaConexion = new NodoVertice*[n];  // osea de quien viene
        int *pesoUltimaConexion = new int[n];// peso de la carretera ultimaConexion-vertice
        NodoVertice **resueltosEnOrden = new NodoVertice*[n];  // resueltos, en orden
        for (i = 0; i < n; i++) {
            resuelto[i] = false;
            distanciaTotal[i] = 0;
            ultimaConexion[i] = NULL;
            pesoUltimaConexion[i] = 0;
        }
        int cantidadResueltos = 1;
        resueltosEnOrden[0] = verticeInicio;
        resuelto[verticeInicio->indice] = true;

        salida << "Algoritmo de Dijkstra" << endl;
        salida << "Punto de partida: " << verticeInicio->codigo << endl;
        salida << "Punto de llegada: " << verticeLlegada->codigo << endl << endl;
        salida << "Nodo resuelto | Nodos no resueltos | Distancia minima | Distancia total | Ultima conexion" << endl;

        bool hayCandidata = true;
        while (!resuelto[verticeLlegada->indice] and hayCandidata) {
            int resueltosAlInicio = cantidadResueltos; // cuantos resueltos habia al empezar esta vuelta

            // menor costo entre todas las carreteras resuelto -> no resuelto
            bool encontrada = false;
            int menorCosto = 0;
            for (i = 0; i < resueltosAlInicio; i++) {
                NodoArista *a = resueltosEnOrden[i]->aristas;
                while (a != NULL) {
                    if (!resuelto[a->destino->indice]) {
                        int costoCandidato = distanciaTotal[resueltosEnOrden[i]->indice] + a->peso;
                        if (!encontrada or costoCandidato < menorCosto) {
                            menorCosto = costoCandidato;
                            encontrada = true;
                        }
                    }
                    a = a->siguiente;
                }
            }

            if (!encontrada) {
                hayCandidata = false; // ya no se puede llegar a mas ciudades
            } else {
                // columnas "Nodo resuelto" y "Nodos no resueltos"
                bool primerResuelto = true;
                for (i = 0; i < resueltosAlInicio; i++) {
                    if (tieneNoResuelto(resueltosEnOrden[i], resuelto)) {
                        if (!primerResuelto)
                            salida << ", ";
                        salida << resueltosEnOrden[i]->codigo;
                        primerResuelto = false;
                    }
                }
                salida << " | ";
                bool primerCandidato = true;
                for (i = 0; i < resueltosAlInicio; i++) {
                    NodoArista *a = resueltosEnOrden[i]->aristas;
                    while (a != NULL) {
                        if (!resuelto[a->destino->indice]) {
                            if (!primerCandidato)
                                salida << ", ";
                            int distanciaDelResuelto = distanciaTotal[resueltosEnOrden[i]->indice];
                            salida << a->destino->codigo << "(" << a->peso;
                            if (distanciaDelResuelto > 0)
                                salida << "+" << distanciaDelResuelto << "=" << (distanciaDelResuelto + a->peso);
                            salida << ")";
                            primerCandidato = false;
                        }
                        a = a->siguiente;
                    }
                }
                salida << " | ";

                //resuelven los vertices baratos
                for (i = 0; i < resueltosAlInicio; i++) {
                    NodoArista *a = resueltosEnOrden[i]->aristas;
                    while (a != NULL) {
                        NodoVertice *vecino = a->destino;
                        if (!resuelto[vecino->indice] and distanciaTotal[resueltosEnOrden[i]->indice] + a->peso == menorCosto) {
                            resuelto[vecino->indice] = true;
                            distanciaTotal[vecino->indice] = menorCosto;
                            ultimaConexion[vecino->indice] = resueltosEnOrden[i];
                            pesoUltimaConexion[vecino->indice] = a->peso;
                            resueltosEnOrden[cantidadResueltos] = vecino;
                            cantidadResueltos++;
                        }
                        a = a->siguiente;
                    }
                }

                // columnas "Distancia minima", "Distancia total" y "Ultima conexion" (de los que se resolvieron en esta vuelta, los otros no)
                for (j = resueltosAlInicio; j < cantidadResueltos; j++) {
                    if (j > resueltosAlInicio)
                        salida << ", ";
                    salida << pesoUltimaConexion[resueltosEnOrden[j]->indice];
                }
                salida << " | " << menorCosto << " | ";
                for (j = resueltosAlInicio; j < cantidadResueltos; j++) {
                    if (j > resueltosAlInicio)
                        salida << ", ";
                    salida << ultimaConexion[resueltosEnOrden[j]->indice]->codigo << "-" << resueltosEnOrden[j]->codigo;
                }
                salida << endl;
            }
        }

        // ruta se hace de llegada a partida con la "ultima conexion"
        bool hayRuta = resuelto[verticeLlegada->indice];
        int largoRuta = 0;
        NodoVertice **ruta = new NodoVertice*[n];
        if (hayRuta) {
            NodoVertice *actual = verticeLlegada;
            while (actual != NULL) {
                ruta[largoRuta] = actual;
                largoRuta++;
                actual = ultimaConexion[actual->indice];
            }
            salida << endl << "Ruta " << verticeInicio->codigo << "-" << verticeLlegada->codigo << ": ";
            for (i = 0; i < largoRuta; i++) {
                if (i > 0)
                    salida << "-";
                salida << ruta[i]->codigo;
            }
            salida << endl << "Ordenada: ";
            for (i = largoRuta - 1; i >= 0; i--) {
                salida << ruta[i]->codigo;
                if (i > 0)
                    salida << "-";
            }
            salida << endl << "Costo: ";
            if (largoRuta == 1) {
                salida << "0";
            } else {
                for (i = largoRuta - 2; i >= 0; i--) {
                    salida << pesoUltimaConexion[ruta[i]->indice];
                    if (i > 0)
                        salida << "+";
                }
            }
            salida << " = " << distanciaTotal[verticeLlegada->indice] << endl;
        } else {
            salida << endl << "No hay ruta de " << verticeInicio->codigo << " a " << verticeLlegada->codigo << " (no estan conectadas)." << endl;
        }
        salida.close();

        if (hayRuta) {
            cout << "Dijkstra guardado en " << archivoSalida << ". Ruta: ";
            for (i = largoRuta - 1; i >= 0; i--) {
                cout << ruta[i]->codigo;
                if (i > 0)
                    cout << "-";
            }
            cout << ", costo " << distanciaTotal[verticeLlegada->indice] << endl;
        } else {
            cout << "No hay ruta de " << verticeInicio->codigo << " a " << verticeLlegada->codigo << ". Tabla guardada en " << archivoSalida << endl;
        }

        return true;
    }
    
    //recorrido en anchura - genera el archivo Anchura.txt
    void anchura(string inicio) {
        NodoVertice *v0 = buscarVertice(inicio);
        if (v0 == NULL) {
            cout << "El vertice " << inicio << " no existe" << endl;
            return;
        }
        reiniciarVisitas();
        Cola cola;
        string ingreso = "", salida = "";
        int paso = 1;

        ofstream archivo("Anchura.txt");
        archivo << "RECORRIDO EN ANCHURA - Punto de partida: " << inicio << endl << endl;
        archivo << "Paso\tAccion\t\tCola (frente -> final)" << endl;

        //el inicio entra primero a la cola
        v0->visitado = true;
        cola.encolar(v0, v0->codigo);
        ingreso += v0->codigo + " ";
        archivo << paso++ << "\tIngresa " << v0->codigo << "\t" << cola.mostrar() << endl;

        while (!cola.vacia()) {
            //sale el del frente
            NodoVertice *v = cola.desencolar();
            salida += v->codigo + " ";
            archivo << paso++ << "\tSale " << v->codigo << "\t\t" << cola.mostrar() << endl;

            //entran sus vecinos que no se han visitado
            NodoArista *a = v->aristas;
            while (a != NULL) {
                NodoVertice *w = a->destino;
                if (!w->visitado) {
                    w->visitado = true;
                    cola.encolar(w, w->codigo);
                    ingreso += w->codigo + " ";
                    archivo << paso++ << "\tIngresa " << w->codigo << "\t" << cola.mostrar() << endl;
                }
                a = a->siguiente;
            }
        }

        archivo << endl << "Orden de ingreso: " << ingreso << endl;
        archivo << "Orden de salida:  " << salida << endl;

        string noVisitados = "";
        NodoVertice *v = primero;
        while (v != NULL) {
            if (!v->visitado)
                noVisitados += v->codigo + " ";
            v = v->siguiente;
        }
        if (noVisitados != "")
            archivo << endl << "No alcanzables desde " << inicio << ": " << noVisitados << endl;
        archivo.close();

        cout << "Orden de salida (anchura): " << salida << endl;
        cout << "Detalle guardado en Anchura.txt" << endl;
    }
    
    //recorrido en profundidad - genera el archivo Profundidad.txt
    void profundidad(string inicio) {
        NodoVertice *v0 = buscarVertice(inicio);
        if (v0 == NULL) {
            cout << "El vertice " << inicio << " no existe" << endl;
            return;
        }
        reiniciarVisitas();
        Pila pila;
        string ingreso = "", salida = "";
        int paso = 1;

        ofstream archivo("Profundidad.txt");
        archivo << "RECORRIDO EN PROFUNDIDAD - Punto de partida: " << inicio << endl << endl;
        archivo << "Paso\tAccion\t\tPila (base -> tope)" << endl;

        v0->visitado = true;
        pila.apilar(v0, v0->codigo);
        ingreso += v0->codigo + " ";
        archivo << paso++ << "\tIngresa " << v0->codigo << "\t" << pila.mostrar() << endl;

        while (!pila.vacia()) {
            NodoVertice *v = pila.verTope();

            NodoVertice *siguienteVertice = NULL;
            NodoArista *a = v->aristas;
            while (a != NULL and siguienteVertice == NULL) {
                if (!a->destino->visitado)
                    siguienteVertice = a->destino;
                a = a->siguiente;
            }

            if (siguienteVertice != NULL) {
                // hay a donde avanzar, ese vecino entra a la pila
                siguienteVertice->visitado = true;
                pila.apilar(siguienteVertice, siguienteVertice->codigo);
                ingreso += siguienteVertice->codigo + " ";
                archivo << paso++ << "\tIngresa " << siguienteVertice->codigo << "\t" << pila.mostrar() << endl;
            } else {
                // ya no tiene vecinos sin visitar, sale de la pila
                pila.desapilar();
                salida += v->codigo + " ";
                archivo << paso++ << "\tSale " << v->codigo << "\t\t" << pila.mostrar() << endl;
            }
        }

        archivo << endl << "Orden de ingreso: " << ingreso << endl;
        archivo << "Orden de salida:  " << salida << endl;

        string noVisitados = "";
        NodoVertice *v = primero;
        while (v != NULL) {
            if (!v->visitado)
                noVisitados += v->codigo + " ";
            v = v->siguiente;
        }
        if (noVisitados != "")
            archivo << endl << "No alcanzables desde " << inicio << ": " << noVisitados << endl;
        archivo.close();

        cout << "Orden de ingreso (profundidad): " << ingreso << endl;
        cout << "Orden de salida (profundidad):  " << salida << endl;
        cout << "Detalle guardado en Profundidad.txt" << endl;
    }

    void imprimir() {
        NodoVertice *v = primero;
        while (v != NULL) {
            cout << v->codigo << " (" << v->nombre << ") -> ";
            NodoArista *a = v->aristas;
            while (a != NULL) {
                cout << "[" << a->destino->codigo << "," << a->peso << "] ";
                a = a->siguiente;
            }
            cout << endl;
            v = v->siguiente;
        }
    }
};












int main() {
	
	/*
    Grafo g1;
    cout << "--- Grafo 1 ---" << endl;
    if (g1.cargarCiudades("Ciudades1.csv") and g1.cargarCarreteras("Carreteras1.csv"))
        g1.imprimir();

    Grafo g2;
    cout << endl << "--- Grafo 2  ---" << endl;
    if (g2.cargarCiudades("Ciudades2.csv") and g2.cargarCarreteras("Carreteras2.csv"))
        g2.imprimir();

	//PRUEBA PUNTO 5
    string inicio;
    cout << endl << "Punto de partida para puntos de articulacion: ";
    cin >> inicio;
    g2.puntosArticulacion(inicio);
    //---
    
    */
    
    
    
    
    
    
        
    // ===================== MENU =====================
    //Grafo 1 (Ciudades1/Carreteras1): Prim, Kruskal, Dijkstra, Anchura, Profundidad
    //Grafo 2 (Ciudades2/Carreteras2): Puntos de articulacion
    Grafo g1, g2;
    bool cargado = false;
    int opcion = -1;
    string inicio, fin;

    while (opcion != 0) {
        cout << endl << "========== MENU ==========" << endl;
        cout << "1. Leer Archivos" << endl;
        cout << "2. Prim" << endl;
        cout << "3. Kruskal" << endl;
        cout << "4. Dijkstra" << endl;
        cout << "5. Puntos de Articulacion" << endl;
        cout << "6. Anchura" << endl;
        cout << "7. Profundidad" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion >= 2 and opcion <= 7 and !cargado) {
            cout << "Primero debe leer los archivos (opcion 1)" << endl;
            continue;
        }

        switch (opcion) {
        case 1:
            if (g1.cargarCiudades("Ciudades1.csv") and g1.cargarCarreteras("Carreteras1.csv")
                and g2.cargarCiudades("Ciudades2.csv") and g2.cargarCarreteras("Carreteras2.csv")) {
                cargado = true;
                cout << "Archivos cargados" << endl;
                cout << "--- Grafo 1 ---" << endl;
                g1.imprimir();
                cout << "--- Grafo 2 ---" << endl;
                g2.imprimir();
            }
            break;
        case 2:
            cout << "Punto de partida: ";
            cin >> inicio;
            g1.prim(inicio, "AEM_Prim.txt");
            break;
        case 3:
            g1.kruskal("AEM_Kruskal.txt");
            break;
        case 4:
        	//cout << "camaron dormido que fue llevado por la corriente" << endl;
            cout << "Punto de partida: ";
            cin >> inicio;
            cout << "Punto de llegada: ";
            cin >> fin;
            g1.dijkstra(inicio, fin, "Dijkstra.txt");
            break;
        case 5:
            cout << "Punto de partida: ";
            cin >> inicio;
            g2.puntosArticulacion(inicio);
            break;
        case 6:
            cout << "Punto de partida: ";
            cin >> inicio;
            g1.anchura(inicio);
            break;
        case 7:
            cout << "Punto de partida: ";
            cin >> inicio;
            g1.profundidad(inicio);
            break;
        case 0:
            cout << "Saliendo..." << endl;
            break;
        default:
            cout << "Opcion invalida" << endl;
        }
    }
    
    
    return 0;
}
