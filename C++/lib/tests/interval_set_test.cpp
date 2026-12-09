#include "common.hpp"
using namespace std;
#include "../IntervalSet.hpp"

template<bool Inv> void run() {
    constexpr int N=40, missing=-99, identity=-1;
    for(int t=0;t<50;++t) {
        IntervalSet<int,int,Inv> s(identity);
        vector<int> a(N,missing), counts(N), totals(N);
        auto add=[&](int l,int r,int v){CHECK(0<=l && l<r && r<=N);for(int i=l;i<r;++i){++counts[i];totals[i]+=v;}};
        auto del=[&](int l,int r,int v){CHECK(0<=l && l<r && r<=N);for(int i=l;i<r;++i){--counts[i];totals[i]-=v;}};
        for(int step=0;step<400;++step) {
            int l=test::integer(0,N-1), r=test::integer(l+1,N), v=test::integer(-3,3), op=test::integer(0,2);
            test::context="invertible="+to_string(Inv)+" trial="+to_string(t)+" step="+to_string(step)+" op="+to_string(op)+" l="+to_string(l)+" r="+to_string(r)+" value="+to_string(v);
            if(op==0){s.update(l,r,v,add,del);fill(a.begin()+l,a.begin()+r,v);}
            if(op==1){s.erase(l,r,add,del);fill(a.begin()+l,a.begin()+r,missing);}
            if(op==2){s.insert(l,r,add,del);fill(a.begin()+l,a.begin()+r,0);}
            vector<tuple<int,int,int>> expected, actual;
            for(int i=0;i<N;) {
                if(a[i]==missing){++i;continue;}
                int j=i+1;while(j<N && a[i]==a[j])++j;
                expected.emplace_back(i,j,a[i]);i=j;
            }
            for(auto node:s.S) actual.emplace_back(node.l,node.r,node.val);
            CHECK(actual==expected);
            for(int i=0;i<N;++i) {
                bool exists=a[i]!=missing;
                CHECK(s.covered(i)==exists);
                CHECK(s[i]==(exists?a[i]:identity));
                CHECK(counts[i]==int(exists) && totals[i]==(exists?a[i]:0));
                int j=i;
                while(exists && j<N && a[j]==a[i]) ++j;
                CHECK(s.get_mex(i)==j);
                CHECK((s.get(i)!=s.end())==exists);
                int next=i;while(next<N && a[next]==missing)++next;
                auto it=s.lower_bound(i);
                CHECK((it==s.end())==(next==N));
                if(next<N) CHECK(it->l<=next && next<it->r);
                int q=test::integer(i,N);
                CHECK(s.covered(i,q)==(q==i || (exists && q<=j)));
                if(q<N) CHECK(s.same(i,q)==(exists && q<j));
            }
        }
    }
}
int main(){
    IntervalSet<int,int> s(vector<int>{1,1,2,2,3},-1);
    CHECK(s.S.size()==3 && !s.covered(0,4));
    s.erase(1,3); CHECK(!s.covered(1) && s[0]==1 && s[3]==2);
    s.update(0,5,4); CHECK(s.S.size()==1 && s.covered(0,5));
    s.insert(5,6); CHECK(s[5]==0 && s.get_mex(5)==6);
    ostringstream out; out<<s; CHECK(!out.str().empty());
    run<true>(); run<false>();
    cout<<"IntervalSet tests passed\n";
}
