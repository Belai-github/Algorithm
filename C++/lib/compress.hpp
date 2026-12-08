// ――――――――――――――――――――――――――――――――
//  compress
// ――――――――――――――――――――――――――――――――
template <class T>
vector<int> compress(vector<T> vec) {
    vector<T> vals = vec;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<int> compressed(vec.size());
    for (int i = 0; i < (int)vec.size(); i++)
        compressed[i] = lower_bound(vals.begin(), vals.end(), vec[i]) - vals.begin();
    return compressed;
}
