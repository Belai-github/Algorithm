#include "common.hpp"
using namespace std;
#include "../isqrt.hpp"
static void verify(unsigned long long n){
    auto r=(unsigned long long)isqrt(n);
    CHECK(r==0 || r<=n/r);
    CHECK(r<ULLONG_MAX && r+1>n/(r+1));
}
int main(){
    for(unsigned long long n=0;n<100000;++n)verify(n);
    for(unsigned long long r:{1ULL,2ULL,65535ULL,65536ULL,2147483648ULL,4294967295ULL}){
        auto n=r*r;verify(n-1);verify(n);verify(n+1);
    }
    verify(ULLONG_MAX);CHECK(isqrt(ULLONG_MAX)==4294967295ULL);
    mt19937_64 gen(test::seed);for(int i=0;i<50000;++i)verify(gen());
}
