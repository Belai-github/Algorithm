#include "common.hpp"
using namespace std;
#include "../Sieve_of_Eratosthenes.hpp"
static bool prime(int n){if(n<2)return false;for(int d=2;d<=n/d;++d)if(n%d==0)return false;return true;}
int main(){
    for(int n:{1,2,3,4,49,100,10000,100000}){
        auto p=Sieve_of_Eratosthenes(n);CHECK(p.size()==(size_t)n+1);
        for(int i=0;i<=n;++i)CHECK(p[i]==prime(i));
    }
    auto p=Sieve_of_Eratosthenes();CHECK(count(p.begin(),p.end(),true)==78498);
}
