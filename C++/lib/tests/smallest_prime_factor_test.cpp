#include "common.hpp"
using namespace std;
using ll=long long;
#include "../SmallestPrimeFactor.hpp"
int main(){
    for(int n:{1,2,10000,17,20000}){
        test::context="n="+to_string(n);spf_init(n);
        CHECK(spf.size()==(size_t)n+1 && spf[0]==-1 && spf[1]==-1);
        CHECK(prime_factors(1LL).empty());
        for(int i=2;i<=n;++i){
            int first=2;while(first<=i/first && i%first)++first;
            if(first>i/first)first=i;
            CHECK(spf[i]==first);
            auto f=prime_factors((long long)i);long long x=1;
            for(auto [p,k]:f){CHECK(p>=2 && k>0 && spf[p]==p);while(k--)x*=p;}
            CHECK(x==i);
        }
    }
}
