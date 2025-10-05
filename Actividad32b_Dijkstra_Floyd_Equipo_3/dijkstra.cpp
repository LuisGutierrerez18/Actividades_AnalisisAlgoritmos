#include <iostream>
#include <vector>
#include <queue>     // Para priority_queue
#include <climits>   // Para INT_MAX
#define INF INT_MAX
using namespace std;

// Implementacion de dijsktra
// Codigo basado en geeksforgeeks

// Funcion para contruir la matriz de adyacencia
vector<vector<int>> constructAdj(vector<vector<int>> &aristas, int v){
    return aristas;
}

vector<int> dijkstra(int v, vector<vector <int>> &aristas, int src){

    // Matriz de adyacencia
    vector<vector<int>> adj = constructAdj(aristas, v);

    // Almacenamos los nodos visitados
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> dist(v, INT_MAX);

    pq.push({0, src});
    dist[src] = 0;

    while(!pq.empty()){
        int u = pq.top().second; // Nodo actual
        int d = pq.top().first; // Distancia actual
        pq.pop();

        // Si ya procesamos este nodo con mejor distancia, continuar
        if (d > dist[u]) continue;

        for(int i = 0; i < v; i++){
            // -1 significa no hay arista, 0 en diagonal es válido
            if(adj[u][i] != -1 && adj[u][i] != 0){
                int peso = adj[u][i];
                if(dist[u] != INT_MAX && dist[u] + peso < dist[i]){
                    dist[i] = dist[u] + peso;
                    pq.push({dist[i], i});
                }
            }
        }
    }
    return dist;
}

// Algoritmo de Floyd
// Codigo basado en geeksforgeeks
vector<vector<int>> floyd(vector<vector<int>> &graph){
    int v = graph.size();
    vector<vector<int>> dist = graph;
    
    // Convertir -1 a infinito para el algoritmo
    for(int i = 0; i < v; i++){
        for(int j = 0; j < v; j++){
            if(dist[i][j] == -1 && i != j){
                dist[i][j] = INT_MAX;
            }
        }
    }

    for(int k = 0; k < v; k++){
        for(int i = 0; i < v; i++){
            for(int j = 0; j < v; j++){
                // Evitar overflow y verificar infinitos
                if(dist[i][k] != INT_MAX && dist[k][j] != INT_MAX &&
                   dist[i][k] + dist[k][j] < dist[i][j]){
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
    return dist;
}

int main(){
    int n;
    cin >> n; // Numero de nodos

    vector<vector<int>> graph(n, vector<int>(n));

    // Leer la matriz de adyacencia
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> graph[i][j];
        }
    }

    cout<< "Dijkstra: " << endl;
    
    for(int i = 0; i < n; i++){ // i = nodo origen
        vector<int> distancias = dijkstra(n, graph, i);
        for(int j = 0; j < n; j++){ // j = nodo destino  
            if(i != j){                           
                cout << "node " << (i + 1) << " to node " << (j + 1) << ":  ";
                if(distancias[j] == INT_MAX){
                    cout << "INF" << endl;
                } else {
                    cout << distancias[j] << endl;
                }
            }
        }
    }
    
    cout << "Floyd: " << endl;
    // Ejecutar el algoritmo de Floyd
    vector<vector<int>> dist = floyd(graph);

    // Imprimir la matriz de distancias
    for(int i = 0; i < dist.size(); i++){
        for(int j = 0; j < n; j++){
            cout << dist[i][j];
            if(j < n - 1) cout << " ";
        }
        cout << endl;
    }

    return 0;
}