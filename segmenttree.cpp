#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
    vector<int> seg;
public:
    SegmentTree(int n) {
        seg.resize(4 * n);
    }

    void build(int idx, int low, int high, int arr[]){
        if (low == high){
            seg[idx] = arr[low];
            return;
        }

        int mid = (low+high)/2;
        build(2*idx+1, low, mid, arr);
        build(2*idx+2, mid+1, high, arr);
        seg[idx] = min(seg[2*idx+1], seg[2*idx+2]);                  // Or seg[idx] = (2*idx+1 + 2*idx+2)
                                                                // Or the comparison/storing operation I want to do
    }

    int query(int idx, int low, int high, int l, int r){
        // no overlap
        // (l, r)[low, high] or [low, high](l, r)
        if (r<low || high<l) return INT_MAX;

        // complete overlap
        // [low, (l, r), high]
        if (low<=l && r<=high) return seg[idx];

        // partial overlap
        int mid = (low+high)>>1;
        int left = query(2*idx+1, low, mid, l, r);
        int right = query(2*idx+2, mid+1, high, l, r);
        return min(left, right);                           // return (2*idx+1 + 2*idx+2)
                                                                // Or the comparison/storing operation I want to do
    }

    void update(int idx, int low, int high, int i, int val){
        if (low == high){
            seg[idx] = val;
            return;
        }

        int mid = (low+high)/2;
        if (i<=mid) update(2*idx+1, low, mid, i, val);
        else update(2*idx+2, mid+1, high, i, val);

        seg[idx] = min(seg[2*idx+1], seg[2*idx+2]);        // Or seg[idx] = (seg[2*idx+1] + seg[2*idx+2])
                                                                // Or the comparison/storing operation I want to do
    }
};
