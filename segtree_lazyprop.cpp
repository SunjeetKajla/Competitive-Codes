#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
    vector<int> seg, lazy;
public:
    SegmentTree(int n) {
        seg.resize(4 * n);
        lazy.resize(4*n);
    }

    void build(int idx, int low, int high, int arr[]){
        if (low == high){
            seg[idx] = arr[low];
            return;
        }

        int mid = (low+high)/2;
        build(2*idx+1, low, mid, arr);
        build(2*idx+2, mid+1, high, arr);
        seg[idx] = seg[2*idx+1]+ seg[2*idx+2];                  // Or seg[idx] = (2*idx+1 + 2*idx+2)
                                                                // Or the comparison/storing operation I want to do
    }

    // Lazy Range Update

    void update(int idx, int low, int high, int l, int r, int val){
        // update the previous remaining updates and propagate downwards
        if (lazy[idx]){
            seg[idx] += (high-low+1)*lazy[idx];
            // propagate downwards
            if (low != high){
                lazy[2*idx+1] = lazy[idx];
                lazy[2*idx+2] = lazy[idx];
            }
            lazy[idx] = 0;
        }

        // No overlap - (l, r)[low, high] or [low, high](l, r)
        if (r < low || high < l){
            return;
        }

        // complete overlap - (l, [low, high], r)
        if (l <= low && high <= r){
            seg[idx] += (high-low+1)*val;
            // propagate downwards
            if (low != high){
                lazy[2*idx+1] = val;
                lazy[2*idx+2] = val;
            }
            return;
        }

        int mid = (low+high)/2;
        update(2*idx+1, low, mid, l, r, val);
        update(2*idx+2, mid+1, high, l, r, val);

        seg[idx] = seg[2*idx+1] + seg[2*idx+2];         // Or seg[idx] = (seg[2*idx+1] + seg[2*idx+2])
                                                        // Or the comparison/storing operation I want to do
    }

    // Range Query

    int query(int idx, int low, int high, int l, int r){

        // update the previous remaining updates and propagate downwards
        if (lazy[idx]){
            seg[idx] += (high-low+1)*lazy[idx];
            // propagate downwards
            if (low != high){
                lazy[2*idx+1] = lazy[idx];
                lazy[2*idx+2] = lazy[idx];
            }
            lazy[idx] = 0;
        }

        // no overlap
        // (l, r)[low, high] or [low, high](l, r)
        if (r<low || high<l) return 0;

        // complete overlap
        // [low, (l, r), high]
        if (low<=l && r<=high) return seg[idx];

        // partial overlap
        int mid = (low+high)>>1;
        int left = query(2*idx+1, low, mid, l, r);
        int right = query(2*idx+2, mid+1, high, l, r);
        return left+right;                           // return (2*idx+1 + 2*idx+2)
                                                                // Or the comparison/storing operation I want to do
    }
};
