#include "common.hpp"
#include "../segtreebeats.hpp"
using namespace std;
using ll=long long;
constexpr ll LINF=0x3f3f3f3f3f3f3f3fLL;
#include "typical_nodes_generated.hpp"
using B=RChminChmaxRS;
using Seg=atcoder::segtree_beats<B::S,B::op,B::e,B::F,B::mapping,B::composition,B::id>;
static void check_range(B::S x,const vector<ll>& a,int l,int r) {
    CHECK(!x.fail && x.sz==(unsigned)(r-l));
    CHECK(x.sum==accumulate(a.begin()+l,a.begin()+r,0LL));
    set<ll> vals(a.begin()+l,a.begin()+r);
    if(vals.empty()){CHECK(x.lo==LINF && x.hi==-LINF);return;}
    CHECK(x.lo==*vals.begin() && x.hi==*vals.rbegin());
    CHECK(x.nlo==(unsigned)count(a.begin()+l,a.begin()+r,x.lo));
    CHECK(x.nhi==(unsigned)count(a.begin()+l,a.begin()+r,x.hi));
    CHECK(x.lo2==(vals.size()==1?LINF:*next(vals.begin())));
    CHECK(x.hi2==(vals.size()==1?-LINF:*next(vals.rbegin())));
}
static bool nonnegative_max(B::S s){return s.hi<=0;}

// Independent noncommutative monoid and lazy assignment mapping.
struct Word {string s;bool fail=false;};
static Word word_combine(Word a,Word b){return {a.s+b.s};}
static Word word_identity(){return {""};}
static Word word_assign_char(char c,Word x){if(c)fill(x.s.begin(),x.s.end(),c);return x;}
static char word_compose(char f,char g){return f?f:g;}
static char word_no_update(){return 0;}
int main(){
    Seg empty; CHECK(empty.all_prod().sz==0 && empty.prod(0,0).sum==0);
    CHECK(empty.max_right<nonnegative_max>(0)==0 && empty.min_left<nonnegative_max>(0)==0);
    Seg zero(5);CHECK(zero.all_prod().sz==0);
    zero.set(2,B::S(7));CHECK(zero.all_prod().sum==7);
    {
        atcoder::segtree_beats<Word,word_combine,word_identity,char,word_assign_char,word_compose,word_no_update> s(vector<Word>{{"a"},{"b"},{"c"},{"d"}});
        CHECK(s.prod(1,4).s=="bcd");s.apply(1,3,'x');CHECK(s.all_prod().s=="axxd");
        s.apply(3,'z');s.set(0,Word{"q"});CHECK(s.prod(0,4).s=="qxxz");
        CHECK(s.max_right(0,[](Word x){return x.s.size()<=2;})==2);
        CHECK(s.min_left(4,[](Word x){return x.s.size()<=2;})==2);
    }
    for(int t=0;t<100;++t){
        int n=test::integer(1,70);
        vector<ll> a(n);for(auto& x:a)x=test::integer(-20,20);
        Seg s(B::from(a));
        for(int i=0;i<600;++i){
            int l=test::integer(0,n),r=test::integer(l,n),op=test::integer(0,7);
            ll v=test::integer(-30,30);
            test::context="trial="+to_string(t)+" step="+to_string(i)+" op="+to_string(op)+" l="+to_string(l)+" r="+to_string(r)+" value="+to_string(v);
            if(op==0){s.apply(l,r,B::F::chmin(v));for(int j=l;j<r;++j)a[j]=min(a[j],v);}
            if(op==1){s.apply(l,r,B::F::chmax(v));for(int j=l;j<r;++j)a[j]=max(a[j],v);}
            if(op==2){s.apply(l,r,B::F::add(v));for(int j=l;j<r;++j)a[j]+=v;}
            if(op==3){ll u=v+test::integer(0,20),bias=test::integer(-5,5);s.apply(l,r,B::F(v,u,bias));for(int j=l;j<r;++j)a[j]=clamp(a[j],v,u)+bias;}
            if(op==4){int j=test::integer(0,n-1);s.set(j,B::S(v));a[j]=v;}
            if(op==5){int j=test::integer(0,n-1);s.apply(j,B::F::add(v));a[j]+=v;}
            check_range(s.prod(l,r),a,l,r);
            check_range(s.all_prod(),a,0,n);
            int j=test::integer(0,n-1);check_range(s.get(j),a,j,j+1);
            if(op>=6){
                auto g=[&](B::S x){return x.hi<=v;};
                int rr=l;while(rr<n && a[rr]<=v)++rr;
                int ll=r;while(ll>0 && a[ll-1]<=v)--ll;
                CHECK(s.max_right(l,g)==rr && s.min_left(r,g)==ll);
            }
        }
    }
    cout<<"segment tree beats tests passed\n";
}
