constexpr int N=6e4;
int q[N], front, back;
struct Edge{int v, nxt=-1;};
Edge E[2][N];// edges E[0] for items, E[1] for groups 
int adj[2][N]; // heads for adj lists, adj[0]for item, adj[1] for group
int idx[2]={0};
inline  void addEdge(int u, int v, bool isGp=0){
    E[isGp][idx[isGp]]={v, adj[isGp][u]};
    adj[isGp][u]=idx[isGp]++;
}
int deg[2][N];
class Solution {
public:
    vector<int> topo_sort(int* adj, int* deg, int sz, bool isGp){
        //Kahn's algorithm
        front=back=0;
        for (int i=0; i<sz; i++)
            if (deg[i]==0) q[back++]=i;
        vector<int> res;
        res.reserve(sz);
        while(front<back){
            int x=q[front++];
            
            res.push_back(x);
            for(int id=adj[x]; id!=-1; id=E[isGp][id].nxt){
                int y=E[isGp][id].v;
                deg[y]--;
                if(deg[y]==0) q[back++]=y;
            }
        }
        for(int i=0; i<sz; i++)
            if(deg[i]>0) return {};
        return res;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        idx[0]=idx[1]=0;
        // isolated item is a group by itself
        for(int i=0; i<n; i++){
            if (group[i]==-1) group[i]=m++;
        }
        memset(adj[0], -1, n*sizeof(int)); // reset for adj[]
        memset(adj[1], -1, m*sizeof(int));
        memset(deg[0], 0, n*sizeof(int));// rest for deg[]
        memset(deg[1], 0, m*sizeof(int));
        
        for(int i=0; i<n; i++){
            int to_i=group[i];
            for(int from: beforeItems[i]){
                int from_j=group[from];
                if(to_i!=from_j){
                    addEdge(from_j, to_i, 1);// group edge
                    deg[1][to_i]++;
                }
                addEdge(from, i, 0); // item edge
                deg[0][i]++;
            }
        }
        vector<int> sort_group=topo_sort(adj[1], deg[1], m, 1);
        vector<int> sort_item=topo_sort(adj[0], deg[0], n, 0); 
        if (sort_group.empty() || sort_item.empty()) return {};

        vector<vector<int>> item_gp(m);
        for(int i: sort_item){
            const int to_i=group[i];
            auto& gp=item_gp[to_i];
            gp.push_back(i);
        }
        
        vector<int> ans;
        for(int i : sort_group) {
            for(int item : item_gp[i]) {
                ans.push_back(item);
            }
        }
        return ans;
    }
};