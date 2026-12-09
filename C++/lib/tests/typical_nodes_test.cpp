#include "common.hpp"
#include <atcoder/segtree>
#include <atcoder/lazysegtree>
#include "../segtreebeats.hpp"
using namespace std;
using namespace atcoder;
using ll=long long;
constexpr ll LINF=0x3f3f3f3f3f3f3f3fLL;
#include "typical_nodes_generated.hpp"

int main() {
    for(int t=0;t<80;++t) {
        int n=test::integer(0,60);
        vector<ll> a(n);
        for(auto& x:a)x=test::integer(-30,30);
        segtree<RMin::S,RMin::op,RMin::e> mn(a);
        segtree<RMax::S,RMax::op,RMax::e> mx(a);
        segtree<RSum::S,RSum::op,RSum::e> sum(a);
        segtree<RMinMax::S,RMinMax::op,RMinMax::e> both(RMinMax::from(a));
        using D=RAddRSum;
        lazy_segtree<D::S,D::op,D::e,D::F,D::mapping,D::composition,D::id> lazy(D::from(a));
        for(int i=0;i<300;++i) {
            test::context="trial="+to_string(t)+" step="+to_string(i);
            if(n && test::integer(0,2)==0){
                int p=test::integer(0,n-1);ll v=test::integer(-30,30);a[p]=v;
                mn.set(p,v);mx.set(p,v);sum.set(p,v);both.set(p,RMinMax::S(v));lazy.set(p,D::S(v));
            }
            int l=test::integer(0,n),r=test::integer(l,n);
            if(test::integer(0,3)==0){
                ll x=test::integer(-10,10);lazy.apply(l,r,x);
                for(int p=l;p<r;++p){a[p]+=x;mn.set(p,a[p]);mx.set(p,a[p]);sum.set(p,a[p]);both.set(p,RMinMax::S(a[p]));}
            }
            ll lo=LINF,hi=-LINF,s=0;
            for(int p=l;p<r;++p){lo=min(lo,a[p]);hi=max(hi,a[p]);s+=a[p];}
            CHECK(mn.prod(l,r)==lo && mx.prod(l,r)==hi && sum.prod(l,r)==s);
            auto b=both.prod(l,r);CHECK(b.min==lo && b.max==hi);
            auto c=lazy.prod(l,r);CHECK(c.val==s && c.len==r-l);
            CHECK(lazy.all_prod().val==accumulate(a.begin(),a.end(),0LL));
        }
    }
    cout<<"typical nodes tests passed\n";
}
