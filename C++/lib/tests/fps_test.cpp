#include "common.hpp"
#include <atcoder/convolution>
using namespace std;
using atcoder::convolution;
using mint = atcoder::modint998244353;
#include "../FPS.hpp"

using V = vector<mint>;
static V mul(const V& a, const V& b) {
    if (a.empty() || b.empty()) return {};
    V c(a.size() + b.size() - 1);
    for (size_t i=0; i<a.size(); ++i)
        for (size_t j=0; j<b.size(); ++j) c[i+j] += a[i]*b[j];
    return c;
}
static V random_poly(int n) {
    V a(n);
    for (auto& x:a) x=test::integer(-100,100);
    return a;
}
static V inverse(const V& a,int d) {
    V b(d);
    for (int i=0;i<d;++i) {
        mint x=(i==0);
        for(int j=1;j<=i && j<(int)a.size();++j) x-=a[j]*b[i-j];
        b[i]=x/a[0];
    }
    return b;
}
static V logarithm(const V& a,int d) {
    V der(a.size()-1);
    for(size_t i=1;i<a.size();++i) der[i-1]=a[i]*mint(i);
    V b=mul(der,inverse(a,d)), c(d);
    for(int i=1;i<d && i-1<(int)b.size();++i) c[i]=b[i-1]/mint(i);
    return c;
}
static V exponential(const V& a,int d) {
    V b(d);
    if(d) b[0]=1;
    for(int i=1;i<d;++i) {
        for(int j=1;j<=i && j<(int)a.size();++j) b[i]+=mint(j)*a[j]*b[i-j];
        b[i]/=mint(i);
    }
    return b;
}
int main() {
    test::context="empty and scalar";
    CHECK(FPS().empty());
    CHECK(FPS(3)==V(3));
    CHECK(FPS(mint(3))==V{3});
    CHECK(FPS(vector<int>{-1,2})==V({-1,2}));
    CHECK(FPS().diff().empty());
    CHECK(FPS().integral()==V{0});
    CHECK((FPS{}*FPS{1}).empty());
    CHECK((mint(3)-FPS{1,2})==V({2,-2}));
    CHECK(FPS{1}.log(5)==V{0});
    CHECK(FPS{1}.log(0).empty());
    CHECK(FPS{1}.inv(0).empty());
    CHECK(FPS{0}.exp(0).empty());
    CHECK(FPS{0}.pow(0,3)==V({1,0,0}));
    CHECK(FPS{0}.pow(5,3)==V(3));
    CHECK((FPS{0,0,2,4}/FPS{0,2})==V({0,1,2}));
    CHECK(weighted_power_sum({}, {}, 5).empty());
    CHECK(FPS{}.multipoint_evaluation({0,1})==V(2));
    for(int t=0;t<180;++t) {
        test::context="trial="+to_string(t);
        int n=test::integer(1,100), m=test::integer(1,100), d=test::integer(0,100);
        V a=random_poly(n), b=random_poly(m);
        if(!a[0].val()) a[0]=1;
        if(!b[0].val()) b[0]=1;
        if(!b.back().val()) b.back()=1;
        FPS f(a), g(b);
        CHECK(f*g==mul(a,b));
        V sum(max(n,m)), sub(max(n,m));
        for(int i=0;i<n;++i) sum[i]=sub[i]=a[i];
        for(int i=0;i<m;++i) {sum[i]+=b[i];sub[i]-=b[i];}
        CHECK(f+g==sum); CHECK(f-g==sub);
        CHECK(f.inv(d)==inverse(a,d));
        CHECK(f.inv()==inverse(a,n));
        V quotient=mul(a,inverse(b,n)); quotient.resize(n);
        CHECK(f/g==quotient);
        CHECK((f/mint(7))*mint(7)==a);
        CHECK(f.integral().diff()==a);
        auto [q,r]=f.poly_div(g);
        V rem=a, expected_q(max(0,n-m+1));
        for(int i=n-m;i>=0;--i) {
            expected_q[i]=rem[i+m-1]/b.back();
            for(int j=0;j<m;++j) rem[i+j]-=expected_q[i]*b[j];
        }
        if(n>=m) rem.resize(m-1);
        CHECK(q==expected_q && r==rem);
        CHECK(f.poly_quotient(g)==q && f.poly_modulo(g)==r);
        a[0]=1;
        auto log=FPS(a).log(d);
        V expected_log=logarithm(a,d);
        if(n==1) expected_log.resize(min(1,d));
        CHECK(log==expected_log);
        V der(n-1);
        for(int i=1;i<n;++i) der[i-1]=a[i]*i;
        V w=mul(der,inverse(a,n)), want(w.size()+1);
        for(size_t i=0;i<w.size();++i) want[i+1]=w[i]/mint(i+1);
        CHECK(FPS(a).log()==want);
        a[0]=0;
        CHECK(FPS(a).exp(d)==exponential(a,d));
        int k=test::integer(0,7);
        V pow(d); if(d) pow[0]=1;
        for(int i=0;i<k;++i) {pow=mul(pow,a);pow.resize(d);}
        CHECK(FPS(a).pow(k,d)==pow);
        V power_input=a; power_input[0]=mint(3);
        V power_expected(d); if(d) power_expected[0]=1;
        for(int i=0;i<k;++i){power_expected=mul(power_expected,power_input);power_expected.resize(d);}
        CHECK(FPS(power_input).pow(k,d)==power_expected);
        V xs=random_poly(test::integer(0,80)), cs=random_poly(xs.size());
        if(xs.size()>=3) xs[0]=xs[1]=0;
        V eval;
        for(mint x:xs) {
            mint y=0; for(auto it=a.rbegin();it!=a.rend();++it) y=y*x+*it;
            eval.push_back(y);
        }
        CHECK(FPS(a).multipoint_evaluation(xs)==eval);
        V powers(d);
        for(size_t i=0;i<xs.size();++i) {
            mint x=cs[i]; for(int j=0;j<d;++j){powers[j]+=x;x*=xs[i];}
        }
        if(xs.empty()) powers.clear();
        CHECK(weighted_power_sum(xs,cs,d)==powers);
    }
    cout<<"FPS tests passed\n";
}
