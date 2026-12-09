#include "common.hpp"
using namespace std;
#include "../divisors.hpp"
int main(){
    for(int n=1;n<=4000;++n){vector<int>want;for(int d=1;d<=n;++d)if(n%d==0)want.push_back(d);CHECK(divisors(n)==want);}
    auto d=divisors(1000000000000LL);CHECK(d.size()==169 && d.front()==1 && d.back()==1000000000000LL);
    for(size_t i=0;i<d.size();++i)CHECK(d[i]*d[d.size()-1-i]==1000000000000LL);
}
