#include "common.hpp"
using namespace std;
constexpr int MOD=998244353;
#include "../mod_pow.hpp"
int main(){
    for(int t=0;t<4000;++t){
        long long a=test::integer(-1000000000,1000000000),m=test::integer(1,1000000000),n=test::integer(0,100);
        long long b=(a%m+m)%m,r=1;for(int i=0;i<n;++i)r=r*b%m;
        CHECK(mod_pow(a,n,m)==r);
    }
    CHECK(mod_pow(0,0,1)==1 && mod_pow(7,1,1)==0);
    CHECK(mod_pow(-2,3,5)==2);
    CHECK(mod_pow(LLONG_MIN,1,LLONG_MAX)==LLONG_MAX-1);
    CHECK(mod_pow(LLONG_MAX-1,LLONG_MAX,LLONG_MAX)==LLONG_MAX-1);
    CHECK(mod_pow(2,10)==1024);
}
