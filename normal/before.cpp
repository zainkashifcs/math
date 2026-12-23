// Compiled against develop with -DBOOST_MATH_NAMESPACE_COMPONENTS=before
#include <boost/math/distributions/normal.hpp>
using before::normal_distribution;
template <class T> T lc(T x) { return before::logcdf(normal_distribution<T>(0, 1), x); }
template <class T> T lq(T x) { return before::logcdf(before::complement(normal_distribution<T>(0, 1), x)); }
float logcdf_before(float x) { return lc(x); }
double logcdf_before(double x) { return lc(x); }
long double logcdf_before(long double x) { return lc(x); }
float logsf_before(float x) { return lq(x); }
double logsf_before(double x) { return lq(x); }
long double logsf_before(long double x) { return lq(x); }
