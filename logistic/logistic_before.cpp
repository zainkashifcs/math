// Compiled against develop with -DBOOST_MATH_NAMESPACE_COMPONENTS=before
#include <boost/math/distributions/logistic.hpp>
template <class T> T lower(T x) { return logcdf(before::logistic_distribution<T>(0, 1), x); }
template <class T> T upper(T x) { return logcdf(complement(before::logistic_distribution<T>(0, 1), x)); }
float lower_before(float x) { return lower(x); }
double lower_before(double x) { return lower(x); }
long double lower_before(long double x) { return lower(x); }
float upper_before(float x) { return upper(x); }
double upper_before(double x) { return upper(x); }
long double upper_before(long double x) { return upper(x); }
