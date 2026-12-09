#include "common.hpp"
using namespace std;
#include "../CumSum2D.hpp"
int main(){
    for(int t=0;t<150;++t){
        test::context="trial="+to_string(t);
        int h=test::integer(1,12),w=test::integer(0,12);vector<vector<long long>> a(h,vector<long long>(w));
        for(auto& row:a)for(auto& x:row)x=test::integer(-100,100);
        CumSum2D<long long> s(a);CHECK(s.s.size()==(size_t)h+1 && s.s[0].size()==(size_t)w+1);
        for(int x=0;x<=h;++x)for(int y=0;y<=w;++y){
            long long sum=0;for(int i=0;i<x;++i)for(int j=0;j<y;++j)sum+=a[i][j];
            CHECK(s.s[x][y]==sum);
        }
        for(int k=0;k<150;++k){
            int x=test::integer(0,h),xx=test::integer(x,h),y=test::integer(0,w),yy=test::integer(y,w);
            long long sum=0;for(int i=x;i<xx;++i)for(int j=y;j<yy;++j)sum+=a[i][j];
            CHECK(s.query(x,y,xx,yy)==sum);
        }
    }
}
