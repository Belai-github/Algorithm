# arbitrary_mod_convolution

異なる 3 つの素数を法とする畳み込み結果を合成し、指定の係数型で結果を返すことを意図した実装です。

```cpp
template <class T>
std::vector<T> arbitrary_convolution(const std::vector<T>& a, const std::vector<T>& b);
```

引数 `a`、`b` は次数の昇順に並べた多項式の係数列です。

現行ヘッダには未宣言の識別子 `m3` があり、インクルード時にコンパイルエラーになります。さらに、想定されている ACL の動的 modint から内部の静的 modint へ直接変換できず、剰余の復元に使う定数も対応する逆元と一致しません。このため、現時点で利用できる畳み込み API はありません。
