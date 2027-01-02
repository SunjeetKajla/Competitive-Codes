#include <bits/stdc++.h>
using namespace std;

vector<bool> vis;

// For Graphs
void bfs(int src, vector<int> v[]){
    queue<int> q;

    q.push(src);
    vis[src] = true;

    while (!q.empty()){
        int u = q.front();
        q.pop();

        for (int i : v[u]){
            if (!vis[i]){
                vis[i] = true;
                q.push(i);
            }
        }
    }
}

// For Trees
void Tbfs(int src, vector<int> v[]){
    queue<pair<int,int>> q;

    q.push({src, -1});

    while (!q.empty()){
        auto [child, parent] = q.front();
        q.pop();

        for (int i : v[child]){
            if (i != parent){
                q.push({i, child});
            }
        }
    }
}

// For Storing the parent of each node in a tree
void bfs(int src, vector<int> v[], int parent[]){
    queue<int> q;

    q.push(src);
    parent[src] = -1;

    while (!q.empty()){
        int child = q.front();
        q.pop();

        for (int i : v[child]){
            if (i != parent[child]){
                parent[i] = child;
                q.push(i);
            }
        }
    }
}