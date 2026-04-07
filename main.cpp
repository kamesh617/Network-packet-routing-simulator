#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
using namespace std;

map<char, vector<pair<char,int>>> g;

void addEdge(char u, char v, int w){
    g[u].push_back({v,w});
    g[v].push_back({u,w});
}

void dijkstra(char s, char e){
    map<char,int> dist;
    map<char,char> prev;

    for(auto x:g) dist[x.first]=1e9;

    priority_queue<pair<int,char>, vector<pair<int,char>>, greater<>> pq;
    dist[s]=0;
    pq.push({0,s});

    while(!pq.empty()){
        auto [cost,u]=pq.top(); pq.pop();

        for(auto [v,w]:g[u]){
            if(cost+w < dist[v]){
                dist[v]=cost+w;
                prev[v]=u;
                pq.push({dist[v],v});
            }
        }
    }

    vector<char> path;
    for(char at=e; at!=s; at=prev[at]) path.push_back(at);
    path.push_back(s);

    reverse(path.begin(), path.end());

    cout<<"Path: ";
    for(char x:path) cout<<x<<" ";
    cout<<"\nCost: "<<dist[e];
}

int main(){
    addEdge('A','B',1);
    addEdge('A','D',4);
    addEdge('B','C',2);
    addEdge('B','E',3);
    addEdge('C','F',5);
    addEdge('D','E',1);
    addEdge('E','F',2);

    char s,e;
    cout<<"Enter source: "; cin>>s;
    cout<<"Enter destination: "; cin>>e;

    dijkstra(s,e);
}
