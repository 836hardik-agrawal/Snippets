void build(int node,int l,int r,vector<int>&a,vector<int>seg[]){
    //if range length is 1 there's only one element to add and no children
    if (l==r){
        seg[node].push_back(a[l]);
        return;
    }
    int mid=(l+r)/2;
    build(node*2+1,l,mid,a,seg);
    build(node*2+2,mid+1,r,a,seg);
    int i=0,j=0;
    // use two pointers to merge the two vectors in O(r-l+1)
    while (i<seg[node*2+1].size() && j<seg[node*2+2].size()){
        if (seg[node*2+1][i]<seg[node*2+2][j]) seg[node].push_back(seg[node*2+1][i++]);
        else seg[node].push_back(seg[node*2+2][j++]);
    }
    while (i<seg[node*2+1].size()) seg[node].push_back(seg[node*2+1][i++]);
    while (j<seg[node*2+2].size()) seg[node].push_back(seg[node*2+2][j++]);
    return;
}
//query
int query(int node,int l,int r,int lx,int rx,int x,vector<int>seg[]){
    //if outside -> 0
    if (l>rx || r<lx) return 0;
    //if inside do binary search
    if (l>=lx && r<=rx){
        int L=0,R=seg[node].size()-1,mid,ans=0;
        while (L<=R){
            mid=(L+R)/2;
            if (seg[node][mid]<x){
                ans=mid+1;
                L=mid+1;
            }else R=mid-1;
        }return ans;
    }
    int mid=(l+r)/2;
    return query(node*2+1,l,mid,lx,rx,x,seg)+query(node*2+2,mid+1,r,lx,rx,x,seg);
}