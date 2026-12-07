#include "../lib/Graph.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <sstream>
#include <string>

using namespace std;

static void test_input_and_traversal(){
    Graph g(5,4);
    istringstream input("1 2\n2 3\n2 4\n4 5\n");
    assert(input>>g);
    assert(g.n()==5 && g.m()==4 && g.is_tree());
    assert(g[1].size()==3 && g.edge(1).from==1);
    vector<int> seen;
    auto d=g.bfs(0,graph::on_discover([&](int v,int){seen.push_back(v);}));
    assert((d.dist==vector<int>{0,1,2,2,3}));
    assert((d.path(4)==vector<int>{0,1,3,4}));
    assert((d.edge_path(4)==vector<int>{0,2,3}));
    assert(seen.size()==5);
    auto filtered=g.bfs(0,graph::allow_edge([](const auto& e){return e.id!=2;}));
    assert(!filtered.reachable(4));
    auto early=g.bfs(0,graph::stop([](int v,int){return v==1;}));
    assert(!early.complete && early.reachable(1) && !early.reachable(4));
    auto multi=g.bfs(vector<int>{0,4,0});
    assert(multi[2]==2 && multi[3]==1);
    vector<int> sz(5,1);
    auto dfs=g.dfs(0,graph::on_return([&](const auto& e){sz[e.from]+=sz[e.to];}));
    assert((sz==vector<int>{5,4,1,2,1}));
    assert(dfs.preorder.size()==5 && dfs.postorder.back()==0);
    auto forest=g.dfs_all();assert(forest.preorder.size()==5);
    Graph z(2,1,graph::zero_based);istringstream zi("0 1");
    assert(zi>>z);
    istringstream invalid("0 2");assert(!(invalid>>z));assert(z.m()==1);
    Tree t(3);istringstream ti("1 2\n1 2");assert(!(ti>>t));assert(t.m()==0);
    WTree wt(2);istringstream wi("1 2 17");assert(wi>>wt);assert(wt.diameter().length==17);
}

static void test_general(){
    WDiGraph g(5);
    g.add_edge(0,1,2);g.add_edge(0,2,1);g.add_edge(2,1,1);g.add_edge(1,3,3);
    vector<int> cnt(5);cnt[0]=1;
    auto d=g.dijkstra(0,
        graph::on_relax([&](const auto& e,auto,auto){cnt[e.to]=cnt[e.from];}),
        graph::on_tie([&](const auto& e,auto){cnt[e.to]+=cnt[e.from];}));
    assert(d[3]==5 && cnt[3]==2 && !d.reachable(4));
    assert(g.dag_shortest_path(0).dist==d.dist);
    assert(g.bellman_ford(0).dist==d.dist);
    assert(g.floyd_warshall()[0]==d.dist);
    auto custom=g.dijkstra(0,graph::edge_cost([](const auto& e){return double(e.cost)/2;}));
    assert(custom[3]==2.5);
    auto multi=g.dijkstra(vector<int>{0,3});assert(multi[3]==0);
    auto top=g.topological_sort();assert(top && top->size()==5);
    g.add_edge(3,1,-4);
    auto neg=g.bellman_ford(0);assert(neg.has_negative_cycle() && neg.negative[1] && neg.negative[3]);
    assert(!neg.negative[2] && neg.path(1).empty() && neg.finite(2));
    auto sc=g.scc();assert(sc.id[1]==sc.id[3] && sc.id[0]!=sc.id[1]);
    auto cg=g.condensation(sc);assert(cg.topological_sort());
    assert(!g.topological_sort());assert(g.find_cycle());
    assert(g.reversed().edge(0).to==0);

    WGraph h(6);
    h.add_edge(0,1,4);h.add_edge(1,2,2);h.add_edge(2,0,3);
    int bridge=h.add_edge(2,3,1);h.add_edge(3,4,5);h.add_edge(3,4,6);
    assert(!h.is_bipartite());
    assert(h.connected_components().size()==2);
    auto l=h.lowlink();assert((l.bridges==vector<int>{bridge}));
    assert((l.articulation_points==vector<int>{2,3}));
    auto blocks=h.biconnected_components();assert(blocks.vertices.size()==4);
    auto tc=h.two_edge_connected_components();assert(tc.size()==3);
    auto mst=h.kruskal();assert(mst.cost==11 && mst.components==2 && mst.edge_ids.size()==4);
    auto cyc=h.find_cycle();assert(cyc && cyc->edge_ids.size()==3);
    Graph e(3);e.add_edge(0,1);e.add_edge(1,2);e.add_edge(2,0);
    auto trail=e.eulerian_trail();assert(trail && trail->edge_ids.size()==3);
    Graph loops(2);loops.add_edge(0,0);loops.add_edge(0,1);loops.add_edge(0,1);
    assert(loops.eulerian_trail() && loops.lowlink().bridges.empty());
    assert(loops.biconnected_components().vertices.size()==2);
    DiGraph de(3);de.add_edge(0,1);de.add_edge(1,2);
    assert(de.eulerian_trail() && !de.eulerian_trail(1));
    Graph disconnected(4);disconnected.add_edge(0,1);disconnected.add_edge(0,1);
    disconnected.add_edge(2,3);disconnected.add_edge(2,3);assert(!disconnected.eulerian_trail());
}

static void test_tree(){
    WTree t(7,vector<tuple<int,int,long long>>{{0,1,2},{0,2,3},{1,3,5},{1,4,1},{2,5,4},{2,6,2}});
    auto r=t.rooted(0);
    assert(r.parent(3)==1 && r.depth(3)==2 && r.subtree_size(1)==3);
    assert(r.lca(3,5)==0 && r.dist(3,5)==14);
    assert(r.kth_ancestor(3,1)==1 && r.kth_ancestor(3,3)==-1);
    assert(r.jump(3,5,2)==0 && r.jump(3,5,5)==-1);
    assert(r.on_path(3,5,1) && !r.on_path(3,5,4));
    assert(r.is_ancestor(2,6) && !r.is_ancestor(1,2));
    assert((r.path(3,5)==vector<int>{3,1,0,2,5}));
    assert((r.edge_path(3,5)==vector<int>{2,0,1,4}));
    auto virtual_t=r.virtual_tree({3,4,5});
    assert(virtual_t.vertices.size()==5 && virtual_t.edges.size()==4 && virtual_t.vertices[0]==0);
    assert(t.diameter().length==14);
    assert((t.centroids()==vector<int>{0}));
    auto cp=t.centroid_decomposition();assert(count(cp.begin(),cp.end(),-1)==1);
    auto top=r.top_down_dp(0LL,[](long long x,const auto& e){return x+e.cost;});
    assert(top==t.distance_from(0));

    auto plus=[](long long a,long long b){return a+b;};
    auto pass=[](long long x,const auto&){return x;};
    auto vertex=[](long long x,int v){return x+v+1;};
    auto a=r.bottom_up_dp(plus,0LL,pass,vertex);
    auto b=r.bottom_up_dp<long long>([](int v,const auto& children){
        long long x=v+1;
        for(auto it=children.rbegin();it!=children.rend();++it)x+=it->value;
        return x;
    });
    assert(a==b && a[0]==28 && a[1]==11);
    auto all=t.rerooting_dp(plus,0LL,pass,vertex);
    assert(all==vector<long long>(7,28));
    // Noncommutative aggregate, with direction-dependent edge transition.
    auto op=[](string a,const string& b){return a+b;};
    auto pe=[](string x,const auto& e){return "["+to_string(e.from)+">"+to_string(e.to)+x+"]";};
    auto pv=[](string x,int v){return "("+to_string(v)+x+")";};
    auto rr=r.rerooting_dp(op,string{},pe,pv);
    for(int v=0;v<7;++v){
        auto rooted=t.rooted(v);
        assert(rooted.bottom_up_dp(op,string{},pe,pv)[v]==rr[v]);
    }
    struct V { long long value; };
    auto distinct_edge=[](const V& x,const auto&){return x.value;};
    auto distinct_vertex=[](long long x,int){return V{x+1};};
    auto distinct_down=r.bottom_up_dp(plus,0LL,distinct_edge,distinct_vertex);
    auto distinct_all=r.rerooting_dp(plus,0LL,distinct_edge,distinct_vertex);
    assert(distinct_down[0].value==7 && distinct_down[1].value==3);
    for(const auto& x:distinct_all)assert(x.value==7);
    auto booldp=r.bottom_up_dp<bool>([](int,const auto& cs){return cs.empty();});
    assert(booldp[3] && !booldp[0]);
    for(int u=0;u<7;++u)for(int v=0;v<7;++v){
        vector<int> reconstructed;
        r.for_each_path(u,v,[&](int l,int h,bool rev){
            if(rev)for(int i=h-1;i>=l;--i)reconstructed.push_back(r.vertex_at(i));
            else for(int i=l;i<h;++i)reconstructed.push_back(r.vertex_at(i));
        });
        assert(reconstructed==r.path(u,v));
        vector<int> es;
        r.for_each_path(u,v,[&](int l,int h,bool rev){
            if(rev)for(int i=h-1;i>=l;--i)es.push_back(r.parent_edge(r.vertex_at(i)));
            else for(int i=l;i<h;++i)es.push_back(r.parent_edge(r.vertex_at(i)));
        },true);
        assert(es==r.edge_path(u,v));
    }
    // Rooted object is an owned snapshot.
    t.add_edge(0,3,0);assert(r.dist(3,5)==14);
}

static void test_random(){
    mt19937 gen(20261207);
    for(int trial=0;trial<100;++trial){
        int n=1+gen()%20;
        WDiGraph g(n);
        for(int i=0;i<60;++i)g.add_edge(gen()%n,gen()%n,gen()%2);
        auto fw=g.floyd_warshall();
        for(int s=0;s<n;++s){
            assert(g.dijkstra(s).dist==fw[s]);
            assert(g.zero_one_bfs(s).dist==fw[s]);
            assert(g.bellman_ford(s).dist==fw[s]);
        }
        Tree t(n);
        for(int i=1;i<n;++i)t.add_edge(gen()%i,i);
        auto r=t.rooted(gen()%n);
        auto rr=t.rerooting_dp(
            [](int a,int b){return max(a,b);},0,
            [](int x,const auto&){return x+1;},[](int x,int){return x;});
        for(int s=0;s<n;++s){
            auto d=t.bfs(s);
            assert(rr[s]==*max_element(d.dist.begin(),d.dist.end()));
            auto [l,h]=r.subtree_interval(s);
            assert(h-l==r.subtree_size(s));
            for(int v=0;v<n;++v){
                assert(r.dist(s,v)==d[v]);
                assert(r.is_ancestor(s,v)==(l<=r.in(v)&&r.in(v)<h));
                auto p=r.path(s,v);
                for(int k=0;k<int(p.size());++k)assert(r.jump(s,v,k)==p[k]);
            }
        }
    }
    for(int trial=0;trial<100;++trial){
        int n=1+gen()%12;
        Graph g(n);
        for(int i=0;i<24;++i)g.add_edge(gen()%n,gen()%n);
        auto count_components=[&](int skip_edge,int skip_vertex){
            vector<unsigned char> seen(n,0);
            int count=0;
            for(int s=0;s<n;++s)if(s!=skip_vertex && !seen[s]){
                ++count;vector<int> st{s};seen[s]=1;
                while(!st.empty()){
                    int v=st.back();st.pop_back();
                    for(const auto& e:g[v])if(e.id!=skip_edge && e.to!=skip_vertex && !seen[e.to]){
                        seen[e.to]=1;st.push_back(e.to);
                    }
                }
            }
            return count;
        };
        int base=count_components(-1,-1);
        vector<int> bridges,cuts;
        for(int id=0;id<g.m();++id)if(count_components(id,-1)>base)bridges.push_back(id);
        for(int v=0;v<n;++v)if(count_components(-1,v)>base)cuts.push_back(v);
        auto low=g.lowlink();assert(low.bridges==bridges && low.articulation_points==cuts);
        DiGraph d(n);
        for(const auto& e:g.edges())d.add_edge(e.from,e.to);
        auto scc=d.scc();auto fw=d.floyd_warshall();
        for(int u=0;u<n;++u)for(int v=0;v<n;++v)
            assert((scc.id[u]==scc.id[v])==(fw[u][v]!=graph::ShortestPathResult<long long>::inf && fw[v][u]!=graph::ShortestPathResult<long long>::inf));
    }
    // Iterative DFS and DP must handle a long path without stack overflow.
    constexpr int N=100000;
    Tree t(N);
    for(int i=1;i<N;++i)t.add_edge(i-1,i);
    auto r=t.rooted();
    auto dp=r.bottom_up_dp([](int a,int b){return a+b;},0,
        [](int x,const auto&){return x;},[](int x,int){return x+1;});
    assert(dp[0]==N && r.lca(N-1,N/2)==N/2);
}

int main(){
    test_input_and_traversal();
    test_general();
    test_tree();
    test_random();
    cout<<"graph tests passed\n";
}
