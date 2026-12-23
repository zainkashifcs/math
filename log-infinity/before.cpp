// Compiled against develop with -DBOOST_MATH_NAMESPACE_COMPONENTS=before
#include <boost/math/distributions/rayleigh.hpp>
template <class T> T lq(T x) { return logcdf(complement(before::rayleigh_distribution<T>(3), x)); }
float before_q(float x) { return lq(x); }
double before_q(double x) { return lq(x); }
long double before_q(long double x) { return lq(x); }
