#include "common.hpp"
using namespace std;
#include "../compress.hpp"
template<class T> void verify(vector<T> a){
    set<T> sorted(a.begin(),a.end());auto r=compress(a);CHECK(r.size()==a.size());
    for(size_t i=0;i<a.size();++i)CHECK(r[i]==distance(sorted.begin(),sorted.lower_bound(a[i])));
}
int main(){
    verify(vector<int>{});verify(vector<string>{"z","abc","z","a"});
    verify(vector<long long>{LLONG_MIN,LLONG_MAX,0,LLONG_MIN});
    for(int t=0;t<400;++t){vector<int>a(test::integer(0,150));for(auto& x:a)x=test::integer(-100,100);verify(a);}
}
