#include "common.hpp"
using namespace std;
#include "../Meguru_method.hpp"
int main(){
    for(int t=0;t<1000;++t){
        int l=test::integer(-1000000,1000000),r=l+test::integer(0,1000000),x=test::integer(l,r);
        test::context="trial="+to_string(t)+" threshold="+to_string(x);
        auto j=[&](int v){return v>=x;};CHECK(Meguru_method(l,r,j)==x);
        double target=x+0.125, lo=l-1.,hi=r+1.,delta=1e-6;
        auto f=[&](double v){return v>=target;};
        double ans=Meguru_method(lo,hi,f,delta);
        CHECK(ans>=target && ans-target<=delta);
        CHECK(Meguru_method(target,hi,f)==target);
    }
    auto j=[](int x){return x>=-1;};
    CHECK(Meguru_method(INT_MIN,-1,j)==-1);
    auto k=[](int x){return x>=INT_MAX;};CHECK(Meguru_method(0,INT_MAX,k)==INT_MAX);
}
