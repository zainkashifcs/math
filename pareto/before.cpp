#include <boost/math/distributions/pareto.hpp>
template <class T> T lc(T x) { return logcdf(complement(before::pareto_distribution<T>(3, 3), x)); }
double before_d(double x) { return lc(x); }
float before_f(float x) { return lc(x); }
