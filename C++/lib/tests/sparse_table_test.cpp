#include "common.hpp"
using namespace std;
#include "../sparse_table.hpp"
int main(){
    auto mn=[](int a,int b){return min(a,b);};
    auto gd=[](int a,int b){return gcd(a,b);};
    sparse_table<int,mn> s;CHECK(s.size()==0);
    for(int t=0;t<150;++t){
        test::context="trial="+to_string(t);
        int n=test::integer(0,90);vector<int>a(n);for(auto& x:a)x=test::integer(0,1000);
        s.build(a);sparse_table<int,gd> g(a);
        CHECK(s.size()==n && g.size()==n);
        for(int l=0;l<n;++l){int low=INT_MAX,d=0;for(int r=l+1;r<=n;++r){
            low=min(low,a[r-1]);d=gcd(d,a[r-1]);CHECK(s.prod(l,r)==low && g.prod(l,r)==d);
        }}
    }
}
