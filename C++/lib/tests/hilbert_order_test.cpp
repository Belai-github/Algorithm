#include "common.hpp"
using namespace std;
#include "../HilbertOrder.hpp"
int main(){
    for(int k=0;k<=8;++k){
        test::context="log="+to_string(k);int n=1<<k;vector<pair<int,int>> pts(n*n,{-1,-1});
        for(int x=0;x<n;++x)for(int y=0;y<n;++y){
            long long d=HilbertOrder(x,y,k);
            CHECK(d>=0 && d<(long long)n*n && pts[d].first==-1);
            CHECK(HilbertOrder(pair<long long,long long>{x,y},k)==d);pts[d]={x,y};
        }
        CHECK(pts.front()==make_pair(0,0) && pts.back()==make_pair(n-1,0));
        for(size_t i=1;i<pts.size();++i)CHECK(abs(pts[i].first-pts[i-1].first)+abs(pts[i].second-pts[i-1].second)==1);
    }
    CHECK(HilbertOrder(0,1,1)==1 && HilbertOrder(1,1,1)==2);
    CHECK(HilbertOrder((1LL<<31)-1,0,31)==(1LL<<62)-1);
    CHECK(HilbertOrder(123,456)==HilbertOrder(123,456,25));
    CHECK(HilbertOrder(pair<long long,long long>{123,456})==HilbertOrder(123,456,20));
}
