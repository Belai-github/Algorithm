#include "common.hpp"
#include "../arbitrary_mod_convolution.hpp"
using namespace std;

template<class M> void test_mod() {
    for(int t=0;t<100;++t) {
        test::context="mod="+to_string(M::mod())+" trial="+to_string(t);
        int n=test::integer(0,180), m=test::integer(0,180);
        if(t==0) n=m=128; // NTT and large CRT coefficients
        if(t==1) n=0;
        if(t==2) m=0;
        if(t==3) n=m=1;
        vector<M> a(n),b(m);
        for(auto& x:a) x=t==0?M(-1):M(test::rng());
        for(auto& x:b) x=t==0?M(-1):M(test::rng());
        vector<M> expected;
        if(n && m) {
            expected.resize(n+m-1);
            for(int i=0;i<n;++i) for(int j=0;j<m;++j) expected[i+j]+=a[i]*b[j];
        }
        CHECK(arbitrary_convolution(a,b)==expected);
    }
}
int main() {
    test_mod<atcoder::modint1000000007>();
    test_mod<atcoder::modint998244353>();
    using M=atcoder::dynamic_modint<0>;
    for(int mod:{1,2,1000,167772161,754974721,1000000007,2147483647}){
        M::set_mod(mod); test_mod<M>();
    }
    cout<<"arbitrary convolution tests passed\n";
}
