#include "common.hpp"
#include "../Euclid.hpp"
int main(){
    CHECK(::gcd(0,0)==0);
    for(long long a=0;a<=200;++a)for(long long b=0;b<=200;++b){
        CHECK(::gcd(a,b)==std::gcd(a,b));if(a||b)CHECK(::lcm(a,b)==std::lcm(a,b));
    }
    for(int t=0;t<2000;++t){
        long long a=test::integer(0,1000000000),b=test::integer(0,1000000000);
        CHECK(::gcd(a,b)==std::gcd(a,b));if(a||b)CHECK(::lcm(a,b)==std::lcm(a,b));
    }
}
