#include <bits/stdc++.h>
using namespace std;

vector <bool> vis;

// For Graph
void dfs(int u, vector<int> v[]){
    vis[u] = true;
    
    for (int i : v[u]){
        if (!vis[i]){
            dfs(i, v);
        }
    }
}

// For Tree
void dfs(int child, int parent, vector<int> v[]){
    for (int i : v[child]){
        if (i != parent){
            dfs(i, child, v);
        }
    }
}