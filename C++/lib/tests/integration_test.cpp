#include "common.hpp"
#include "../../pch/pch.hpp"
#include <atcoder/convolution>
#include <atcoder/segtree>
#include <atcoder/lazysegtree>
#include <atcoder/dsu>
#include "../template/abbreviation.hpp"
#include "../template/constexpr.hpp"
#include "../template/preprocessor.hpp"
#include "../template/pair_overload.hpp"
#include "../template/iostream_overload.hpp"
#include "../template/util_func.hpp"

#include "../Graph.hpp"
#include "../Aho_Corasick.hpp"
#include "../CumSum2D.hpp"
#include "../Euclid.hpp"
#ifndef USE_DYNAMIC_MOD
#include "../FPS.hpp"
#endif
#include "../HilbertOrder.hpp"
#include "../ImplicitDijkstra.hpp"
#include "../IntervalSet.hpp"
#include "../Meguru_method.hpp"
#include "../Mo's_Algorithm.hpp"
#include "../OrderStatisticTree.hpp"
#include "../Sieve_of_Eratosthenes.hpp"
#include "../SmallestPrimeFactor.hpp"
#include "../arbitrary_mod_convolution.hpp"
#include "../compress.hpp"
#include "../divisors.hpp"
#include "../exdsu.hpp"
#include "../factorial.hpp"
#include "../isqrt.hpp"
#include "../mod_pow.hpp"
#include "../prime_factors.hpp"
#include "../segtreebeats.hpp"
#include "../sparse_table.hpp"
#include "typical_nodes_generated.hpp"
// Repeated include verifies guards.
#include "../Graph.hpp"
#include "../template/preprocessor.hpp"
#include "../HilbertOrder.hpp"
#include "../prime_factors.hpp"

int main(){
#ifdef USE_DYNAMIC_MOD
    mint::set_mod(1000000007);
#endif
    test::context="template aliases and stream operations";
    vl a(3);vvi b(2,vi(2));vp pairs(2);array<int,2> arr{};
    tuple<int,string,ll> tup;vm coeffs(2);
    istringstream in("3 1 2 4 5 6 7 1 2 3 4 9 8 5 abc 6 11 -2");
    CHECK(in>>a>>b>>pairs>>arr>>tup>>coeffs);
    CHECK(a==vl({3,1,2}) && b==vvi({{4,5},{6,7}}));
    CHECK(pairs==vp({{1,2},{3,4}}) && arr==array<int,2>{9,8});
    CHECK(tup==make_tuple(5,string("abc"),6LL) && coeffs==vm({11,-2}));
    vl x(2);vi y(2);istringstream zipped("7 8 9 10");CHECK(zipped>>zip(x,y));
    CHECK(x==vl({7,9}) && y==vi({8,10}));
    ostringstream out;out<<a<<' '<<pairs<<' '<<arr<<' '<<tup<<' '<<map<int,int>{{1,2}};
    CHECK(out.str()=="[3, 1, 2] [(1, 2), (3, 4)] [9, 8] (5, abc, 6) {1: 2}");
    ostringstream captured;auto old=cout.rdbuf(captured.rdbuf());
    cout<<a<<el;yn(true);yn(false);Yes;No;
    cout.rdbuf(old);CHECK(captured.str()=="3 1 2\nYes\nNo\nYes\nNo\n");
    sort(all(a));CHECK(a==vl({1,2,3}));CHECK(accumulate(call(a),0LL)==6);
    sort(rall(a));CHECK(a==vl({3,2,1}));
    ll sum=0;rep(i,3)sum+=i;repr(i,3)sum+=i;reg(i,1,3)sum+=i;regr(i,1,3)sum+=i;
    each(v,a)sum+=v;each2(u,v,pairs)sum+=u+v;CHECK(sum==28);
    CHECK(MAX(a)==3 && MIN(a)==1 && BIT(5)==32 && between(0,2,3));
    CHECK(Equals(0.1+0.2,0.3));CHECK(DIR4.size()==4 && DIR8.size()==8 && DIR_KNIGHT.size()==8);
    pl u{2,3},v{4,5};CHECK(u+v==pl(6,8) && u-v==pl(-2,-2) && u*v==pl(8,15));
    CHECK(2LL*u==pl(4,6) && u*3LL==pl(6,9) && -u==pl(-2,-3) && dot(u,v)==23);
    ll z=0;CHECK(chmax(z,5LL) && !chmax(z,4LL));CHECK(chmin(z,2LL) && !chmin(z,3LL));
    CHECK(popcnt(15u)==4 && bitwid(16u)==5 && ctz(16u)==4 && ctz(0u)==numeric_limits<unsigned>::digits);
    CHECK(scanl(vi{1,2,3})==vi({0,1,3,6}));
    CHECK(scanl(vi{2,3,4},multiplies<>{})==vi({1,2,6,24}));
    CHECK(scanl(vi{3,1,2},[](int a,int b){return min(a,b);},INT_MAX)==vi({INT_MAX,3,1,1}));
    test::context="combined libraries";
    WGraph g(3,2);istringstream edges("1 2 4 2 3 7");CHECK(edges>>g);
    int visited=0;auto d=g.dijkstra(0,graph::on_settle([&](int,ll){++visited;}));
    CHECK(d[2]==11 && visited==3);
    CHECK(g.rooted().lca(1,2)==1);
    atcoder::dsu uf(3);uf.merge(0,1);atcoder::exdsu<> ex(3);ex.merge(0,1);
    CHECK(uf.same(0,1)&&ex.same(0,1));
    spf_init(100);CHECK(prime_factors(60LL)==prime_factors<long long>(60LL));
    CHECK(::gcd(18LL,24LL)==6 && ::lcm(18LL,24LL)==72);
    fact_init(10);CHECK(comb(5,2)==10);
    CHECK(arbitrary_convolution(vm{1,2},vm{3,4})==vm({3,10,8}));
#ifndef USE_DYNAMIC_MOD
    CHECK(FPS{1,-1}.inv(4)==vm({1,1,1,1}));
#endif
    CHECK(compress(vi{3,1,3})==vi({1,0,1}));
    CHECK(divisors(6)==vi({1,2,3,6}));
    CHECK(isqrt(100)==10 && mod_pow(2,10)==1024);
    CHECK(Sieve_of_Eratosthenes(10)[7]);
    Aho_Corasick_26 ac(vector<string>{"a","ab"});CHECK(ac.search("ab").size()==2);
    CumSum2D<int> cs(vvi{{1,2},{3,4}});CHECK(cs.query(0,0,2,2)==10);
    IntervalSet<int,int> intervals(-1);intervals.update(1,3,4);CHECK(intervals[2]==4);
    indexed_set<int> ordered(vi{3,2,1});CHECK(ordered[1]==2);
    auto j=[](int i){return i>=7;};CHECK(Meguru_method(0,10,j)==7);
    auto sp=[](int a,int b){return min(a,b);};sparse_table<int,sp> st(vi{3,1,2});CHECK(st.prod(0,3)==1);
    CHECK(HilbertOrder(1,1,1)==2);
    Mo mo(vector<pair<int,int>>{{0,2}},true);int total=0;
    mo.solve([&](int i){total+=a[i];},[&](int i){total-=a[i];},[&](size_t){CHECK(total==5);});
    CHECK(ImplicitDijkstraSequence<int>(0,[](int){return vector<pair<int,int>>{};}).size()==1);
    using D=RChminChmaxRS;
    atcoder::segtree_beats<D::S,D::op,D::e,D::F,D::mapping,D::composition,D::id> seg(D::from(a));
    seg.apply(0,3,D::F::chmin(2));CHECK(seg.all_prod().sum==5);
    cout<<"integration tests passed\n";
}
