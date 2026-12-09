#include "common.hpp"
using namespace std;
#include "../Aho_Corasick.hpp"
using Match=tuple<int,int,int>;
static string word(int n,const string& alphabet){string s;while(n--)s+=alphabet[test::integer(0,(int)alphabet.size()-1)];return s;}
template<class AC> void verify(const AC& ac,const vector<string>& patterns,const string& s){
    vector<Match> expected,actual,callbacks;
    map<string,int> last;for(int i=0;i<(int)patterns.size();++i)last[patterns[i]]=i;
    for(int r=1;r<=(int)s.size();++r){
        vector<Match> ending;
        for(auto& [w,id]:last)if((int)w.size()<=r && s.compare(r-w.size(),w.size(),w)==0)
            ending.emplace_back(id,r-w.size(),r);
        sort(ending.begin(),ending.end(),[](auto a,auto b){return get<1>(a)<get<1>(b);});
        expected.insert(expected.end(),ending.begin(),ending.end());
    }
    for(auto m:ac.search(s))actual.emplace_back(m.word_id,m.l,m.r);
    ac.search(s,[&](int i,int l,int r){callbacks.emplace_back(i,l,r);});
    CHECK(actual==expected && callbacks==expected);
    CHECK(ac.has_build && ac.words==patterns);
    int v=0;for(char c:s){v=ac.go(v,c);CHECK(v>=0 && v<(int)ac.nodes.size());}
}
int main(){
    verify(Aho_Corasick(),{},"abc");
    for(int t=0;t<250;++t){
        test::context="trial="+to_string(t);
        vector<string> patterns;
        for(int i=0,n=test::integer(0,25);i<n;++i)patterns.push_back(word(test::integer(1,7),"abc"));
        if(t==0)patterns={"a","aa","aaa","aa","ba"};
        string s=word(test::integer(0,70),"abcd");
        verify(Aho_Corasick(patterns),patterns,s);
        verify(Aho_Corasick_26(patterns),patterns,s);
        Aho_Corasick_26 ac;for(auto& w:patterns)ac.add(w);ac.build();verify(ac,patterns,s);
        for(auto& w:patterns)for(char& c:w)if(c=='b')c='?';
        verify(Aho_Corasick(patterns),patterns,word(40,"a?c!"));
    }
}
