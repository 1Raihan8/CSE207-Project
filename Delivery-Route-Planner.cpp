#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> G(101);
int Cost[101][101];
vector<int> Dis(101, INT_MAX);
vector<int> Color(101, -1);
vector<int> Parent(101, -1);

void inputList(int n, int e);
void Dijkstra(int s);
void printResult(int n);
void printPath(int v);

int main(){
    int nodes, edges;
    int source = 0;

    cout << "Enter number of customers and roads: " << endl;
    cin >> nodes >> edges;

    inputList(nodes, edges);

    Dijkstra(source);

    printResult(nodes);

    return 0;
}

void inputList(int n, int e){
    int u, v, w;
    for(int i = 0; i < 101; i++){
        for(int j = 0; j < 101; j++){
            Cost[i][j] = INT_MAX;
        }
    }

    cout << "Enter edges and distances (u v w): " << endl;
    for(int i = 0; i < e; i++){
        cin >> u >> v >> w;

        G[u].push_back(v);
        G[v].push_back(u);

        Cost[u][v] = w;
        Cost[v][u] = w;
    }

    cout << "Input Complete" << endl << endl;
}

void Dijkstra(int s){
    int u, v;
    queue<int> Q;
    Dis[s] = 0;
    Q.push(s);
    Color[s] = 0;

    while(!Q.empty()){
        u = Q.front();
        Q.pop();

        for(int i = 0; i < G[u].size(); i++){
            v = G[u][i];

            if(Dis[u] + Cost[u][v] < Dis[v]){
                Dis[v] = Dis[u] + Cost[u][v];
                Parent[v] = u;

                if(Color[v] != 0){
                    Q.push(v);
                    Color[v] = 0;
                }
            }
        }
        Color[u] = 1;
    }
}

void printPath(int v){
    if(v == -1){
        return;
    }

    printPath(Parent[v]);

    if(Parent[v] != -1){
        cout << " -> ";
    }

    cout << v;
}

void printResult(int n){
    for(int i = 1; i <= n; i++){
        if(Dis[i] == INT_MAX){
            cout << "Customer " << i << ": Not reachable" << endl;
        }
        else{
            cout << "Customer " << i << ": Minimum Distance = " << Dis[i] << ", Path = ";
            printPath(i);
            cout << endl;
        }
    }
}