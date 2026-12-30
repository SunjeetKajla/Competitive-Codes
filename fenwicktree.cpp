#include <bits/stdc++.h>
using namespace std;

// Fenwick Tree uses bits/ powers of 2s in indexes to hold an element responsible for other elements
// To update elements, we go up the indexes; To query, we go down the indexes

// The below Fenwick tree is for prefix sum, both query and update in log(n) time

// In binary lifting, we find the upper bound by traversing front and back with decreasing powers of 2

class FenwickTree{
    vector<int> fen;
public:
    FenwickTree(int n){
        fen.resize(n);
    }

    void update(int i, int add, vector<int>& fen, int n){
        while (i<n) {
            fen[i] += add;
            i += (i & (-i));
        }
    }

    int query(int i, vector<int>& fen) {
        int s = 0;
        while (i>0) {
            s += fen[i];
            i -= (i & (-i));
        }
        return s;
    }

    int rangeSum(int l, int r, vector<int> & fen){
        return query(r, fen) - query(l-1, fen);
    }

    int BinaryLiftingfind(int k, vector<int>& fen, int n){
        int curr = 0, ans = 0, prevSum = 0;
        for (int i=log2(n); i>=0; i--) { // or 20 instead of log2(n) cuz 2^20 exceeds 10^6
            if (fen[curr + (1<<i)] + prevSum < k){
                curr += (1<<i);
                prevSum += fen[curr];
            }
        }
        return curr+1;
    }
};