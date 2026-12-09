#include "common.hpp"
using namespace std;
#include "../Mo's_Algorithm.hpp"
int main(){
    for(int t=0;t<180;++t){
        test::context="trial="+to_string(t);
        int n=test::integer(0,50),q=test::integer(0,100);
        vector<int>a(n);for(auto& x:a)x=test::integer(-8,8);
        vector<pair<int,int>> queries(q);
        for(auto& [l,r]:queries){l=test::integer(0,n);r=test::integer(l,n);}
        Mo mo(queries,true);
        vector<long long> expected(q),actual(q);
        for(int i=0;i<q;++i){auto [l,r]=queries[i];expected[i]=accumulate(a.begin()+l,a.begin()+r,0LL);}
        long long sum=0;vector<int> seen(n),called(q);
        mo.solve([&](int i){CHECK(i>=0 && i<n && !seen[i]);seen[i]=1;sum+=a[i];},
                 [&](int i){CHECK(i>=0 && i<n && seen[i]);seen[i]=0;sum-=a[i];},
                 [&](size_t i){CHECK(!called[i]++);actual[i]=sum;});
        CHECK(expected==actual);
        for(int x:called)CHECK(x==1);
        // Ordered callbacks: maintain an explicit deque of current indices.
        deque<int> active;
        mo.solve([&](int i){active.push_front(i);},[&](int i){active.push_back(i);},
            [&](int i){CHECK(!active.empty() && active.front()==i);active.pop_front();},
            [&](int i){CHECK(!active.empty() && active.back()==i);active.pop_back();},
            [&](size_t i){auto [l,r]=queries[i];vector<int> want(r-l);iota(want.begin(),want.end(),l);CHECK(vector<int>(active.begin(),active.end())==want);});
        vector<pair<int,int>> one;vector<long long> expect_one;
        for(int i=0;i<q;++i)if(queries[i].first<queries[i].second){auto [l,r]=queries[i];one.emplace_back(l+1,r);expect_one.push_back(expected[i]);}
        Mo default_input(one);
        sum=0;actual.assign(one.size(),0);
        default_input.solve([&](int i){sum+=a[i];},[&](int i){sum-=a[i];},[&](size_t i){actual[i]=sum;});
        CHECK(actual==expect_one);
    }
}
