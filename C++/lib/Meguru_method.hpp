#ifndef ALGORITHM_LIB_MEGURU_METHOD_HPP
#define ALGORITHM_LIB_MEGURU_METHOD_HPP 1

// ――――――――――――――――――――――――――――――――
//  Meguru method
// ――――――――――――――――――――――――――――――――
template <typename Judge>
int Meguru_method(int ng, int ok, Judge& judge) {
    static_assert(is_convertible_v<decltype(judge), function<bool(int)>>,
                  "judge must work as bool(int)");
    if (judge(ng)) return ng;
    while (ok - ng > 1) {
        int m = ng + (ok - ng) / 2;
        if (judge(m))
            ok = m;
        else
            ng = m;
    }
    return ok;
}
template <typename Judge>
double Meguru_method(double ng, double ok, Judge& judge, double delta = 1e-9) {
    static_assert(is_convertible_v<decltype(judge), function<bool(double)>>,
                  "judge must work as bool(double)");
    if (judge(ng)) return ng;
    while (ok - ng > delta) {
        double m = ng + (ok - ng) / 2;
        if (judge(m))
            ok = m;
        else
            ng = m;
    }
    return ok;
}

#endif  // ALGORITHM_LIB_MEGURU_METHOD_HPP
