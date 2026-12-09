#include "common.hpp"
using namespace std;
#include "../ImplicitDijkstra.hpp"
int main(){
    constexpr long long inf=1LL<<50;
    for(int t=0;t<250;++t){
        int n=test::integer(1,25),s=test::integer(0,n-1);
        test::context="trial="+to_string(t);
        vector<vector<pair<int,long long>>> g(n);
        vector<vector<long long>> d(n,vector<long long>(n,inf));
        for(int i=0;i<n;++i)d[i][i]=0;
        for(int i=0,m=test::integer(0,n*n);i<m;++i){
            int a=test::integer(0,n-1),b=test::integer(0,n-1),w=test::integer(0,20);
            g[a].emplace_back(b,w);d[a][b]=min(d[a][b],(long long)w);
        }
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
        auto expand=[&](int v){return g[v];};
        auto full=ImplicitDijkstraSequence<long long>(s,expand);
        CHECK(!full.empty() && full.front()==make_pair(0LL,s));
        vector<int> seen(n);
        long long prev=-1;
        for(auto [dist,v]:full){CHECK(!seen[v]++ && dist==d[s][v] && prev<=dist);prev=dist;}
        for(int v=0;v<n;++v)CHECK(bool(seen[v])==(d[s][v]!=inf));
        int k=test::integer(1,n+2);
        auto partial=ImplicitDijkstraSequence<long long>(s,expand,k);
        CHECK(partial==vector<pair<long long,int>>(full.begin(),full.begin()+min((int)full.size(),k)));
        CHECK(ImplicitDijkstraSequence<long long>(s,expand,0)==full);
        // A rooted tree has a unique path to each state.
        vector<vector<pair<int,long long>>> tree(n);vector<long long> dep(n);
        for(int v=1;v<n;++v){int u=test::integer(0,v-1),w=test::integer(0,20);tree[u].emplace_back(v,w);dep[v]=dep[u]+w;}
        auto res=ImplicitDijkstraSequence<long long,true>(0,[&](int v){return tree[v];});
        CHECK(res.size()==(size_t)n);
        for(auto [dist,v]:res)CHECK(dist==dep[v]);
    }
    using State=pair<int,int>;
    auto res=ImplicitDijkstraSequence<int>(State{0,0},[](State s){
        vector<pair<State,int>> edges;
        if(s.first<3)edges.push_back({{s.first+1,s.second},2});
        if(s.second<2)edges.push_back({{s.first,s.second+1},3});
        return edges;
    });
    CHECK(res.size()==12);
    for(auto [d,s]:res)CHECK(d==2*s.first+3*s.second);
}
