#include "common.hpp"
#include "../exdsu.hpp"
using namespace std;
int main() {
    atcoder::exdsu<> empty;
    CHECK(empty.groups().empty());
    atcoder::exdsu<> plain(3);
    CHECK(!plain.same(0,1)); plain.merge(0,1); CHECK(plain.size(1)==2);
    auto zero=[] {return 0LL;};
    auto in_place=[](long long& a,long long& b){a+=b;};
    atcoder::exdsu aggregate(vector<long long>{2,3,4},in_place,zero);
    aggregate.merge(0,1); CHECK(aggregate.get(0)==5); CHECK(aggregate.apply(1,7)==12);
    atcoder::exdsu monoid(3,plus<long long>{},zero);
    CHECK(monoid.get(0)==0); monoid.apply(1,4);monoid.merge(0,1);CHECK(monoid.get(0)==4);
    atcoder::exdsu potential_only(3,atcoder::potential<long long>());
    potential_only.merge(0,1,5);potential_only.merge(2,1,-7);
    CHECK(potential_only.diff(0,2)==12);
    auto add=[](int a,int b){return (a+b)%7;};
    auto neg=[](int a){return (7-a)%7;};
    atcoder::exdsu mod(3,atcoder::potential<int>(add,neg,[]{return 0;}));
    mod.merge(0,1,6);mod.merge(1,2,3);CHECK(mod.diff(0,2)==2);
    for(int t=0;t<100;++t) {
        int n=test::integer(1,40);
        vector<int> group(n); iota(group.begin(),group.end(),0);
        vector<long long> val(n), weight(n);
        for(auto& x:val)x=test::integer(-20,20);
        atcoder::exdsu d(val,plus<long long>{},zero,atcoder::potential<long long>());
        for(int step=0;step<200;++step) {
            int a=test::integer(0,n-1), b=test::integer(0,n-1);
            long long w=test::integer(-20,20);
            int op=test::integer(0,3);
            test::context="trial="+to_string(t)+" step="+to_string(step)+" a="+to_string(a)+" b="+to_string(b)+" op="+to_string(op);
            if(op<=1) {
                if(op==1)w=0;
                int x=group[a],y=group[b];
                if(x!=y) {
                    long long delta=weight[a]+w-weight[b];
                    for(int i=0;i<n;++i) if(group[i]==y){group[i]=x;weight[i]+=delta;}
                }
                int leader=op==0?d.merge(a,b,w):d.merge(a,b);
                CHECK(leader==d.leader(a) && leader==d.leader(b));
            } else if(op==2) {
                val[a]+=w;
                long long sum=0;for(int i=0;i<n;++i)if(group[i]==group[a])sum+=val[i];
                CHECK(d.apply(a,w)==sum);
            }
            for(int i=0;i<n;++i) {
                int size=0;long long sum=0;
                for(int j=0;j<n;++j) if(group[i]==group[j]) {++size;sum+=val[j];}
                CHECK(d.size(i)==size && d.get(i)==sum);
                CHECK(d.potential(i)==weight[i]-weight[d.leader(i)]);
                int j=test::integer(0,n-1);
                CHECK(d.same(i,j)==(group[i]==group[j]));
                if(group[i]==group[j]) CHECK(d.diff(i,j)==weight[j]-weight[i]);
            }
            if(step%20==0){
                auto groups=d.groups();vector<vector<int>> expected(n);
                for(int i=0;i<n;++i)expected[group[i]].push_back(i);
                erase_if(expected,[](auto& x){return x.empty();});
                sort(groups.begin(),groups.end());sort(expected.begin(),expected.end());
                CHECK(groups==expected);
            }
        }
    }
    cout<<"exdsu tests passed\n";
}
