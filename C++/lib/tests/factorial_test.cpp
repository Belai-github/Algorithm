#include "common.hpp"
#include <atcoder/modint>
using namespace std;
using mint=atcoder::modint998244353;
#include "../factorial.hpp"
int main(){
    for(int n:{0,1,100,10,200}){
        fact_init(n);CHECK(fact.size()==(size_t)n+1 && invf.size()==fact.size());
        vector<mint> row{1};mint f=1;
        for(int i=0;i<=n;++i){
            if(i){f*=i;row.resize(i+1);for(int j=i;j>=1;--j)row[j]+=row[j-1];}
            CHECK(fact[i]==f && invf[i]*f==1);
            for(int j=0;j<=i;++j)CHECK(comb(i,j)==row[j]);
            CHECK(comb(i,-1)==0 && comb(i,i+1)==0);
        }
    }
}
