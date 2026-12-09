#include "common.hpp"
using namespace std;
#include "../prime_factors.hpp"
int main(){
    for(int n=1;n<=20000;++n){
        auto f=prime_factors(n);long long r=1;
        for(auto [p,k]:f){CHECK(p>=2 && k>0);for(int d=2;d<=p/d;++d)CHECK(p%d!=0);while(k--)r*=p;}
        CHECK(r==n);
    }
    CHECK(prime_factors(1LL).empty());
    CHECK(prime_factors(1000000000000LL)==(unordered_map<long long,int>{{2,12},{5,12}}));
    CHECK(prime_factors(1000000007LL)==(unordered_map<long long,int>{{1000000007,1}}));
}
