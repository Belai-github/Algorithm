#include "common.hpp"
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include "../OrderStatisticTree.hpp"
using namespace std;
template<class S> void bounds(S& s) {
    for(int k:{-1,(int)s.size()}) {
        bool thrown=false;
        try{(void)s.kth(k);}catch(const out_of_range&){thrown=true;}
        CHECK(thrown);
    }
}
template<class Comp> void run() {
    Comp comp;
    indexed_set<int,Comp> s(vector<int>{2,1,2});
    indexed_multiset<int,Comp> m(vector<int>{2,1,2});
    set<int,Comp> a{2,1}; multiset<int,Comp> b{2,1,2};
    for(int step=0;step<5000;++step) {
        int x=test::integer(-30,30), y=test::integer(-30,30),op=test::integer(0,5);
        test::context="step="+to_string(step)+" op="+to_string(op)+" x="+to_string(x);
        if(op<=2){s.insert(x);a.insert(x);m.insert(x);b.insert(x);}
        else if(op==3){
            s.erase(x);a.erase(x);
            auto it=b.find(x);CHECK(m.erase_one(x)==(it!=b.end()));if(it!=b.end())b.erase(it);
        }else if(op==4){CHECK(m.erase_all(x)==(int)b.erase(x));}
        else if(step%71==0){s.clear();a.clear();m.clear();b.clear();}
        CHECK(s.size()==a.size() && m.size()==(int)b.size());
        CHECK(s.empty()==a.empty() && m.empty()==b.empty());
        CHECK(s.contains(x)==a.contains(x));
        CHECK(s.rank(x)==distance(a.begin(),a.lower_bound(x)));
        CHECK(m.rank(x)==distance(b.begin(),b.lower_bound(x)));
        CHECK(m.rank_upper(x)==distance(b.begin(),b.upper_bound(x)));
        CHECK(m.count(x)==(int)b.count(x));
        if(comp(y,x))swap(x,y);
        CHECK(m.count(x,y)==distance(b.lower_bound(x),b.lower_bound(y)));
        int i=0;for(int v:a){CHECK(s[i]==v && s.kth(i)==v);++i;}
        i=0;for(int v:b){CHECK(m[i]==v && m.kth(i)==v);++i;}
        if(step%20==0){bounds(s);bounds(m);auto copy=m;copy.insert(200);CHECK(copy.size()==m.size()+1);}
    }
}
int main(){run<less<int>>();run<greater<int>>();cout<<"order statistic tree tests passed\n";}
