// ULPs plots of logcdf(normal(0, 1), x) and its complement: develop (orange) and this branch (steelblue).
// Reference: ref.hpp, cpp_bin_float_50, a Taylor series and Laplace's continued fraction, not Boost.Math's erfc.
#include "ref.hpp"
#include <boost/math/distributions/normal.hpp>
#include <boost/math/tools/ulps_plot.hpp>
#include <iostream>
using boost::math::tools::ulps_plot;
using PreciseReal = boost::multiprecision::cpp_bin_float_50;
float logcdf_before(float); double logcdf_before(double); long double logcdf_before(long double);
float logsf_before(float); double logsf_before(double); long double logsf_before(long double);

template <class T, class P, class B, class A>
void draw(P precise, B before, A after, T a, T b, double clip, bool log_x, std::string const& what, std::string const& file)
{
   ulps_plot<P, PreciseReal, T> plot(precise, a, b, 2500, false, 42, log_x);
   plot.clip(clip).width(900).title(what + ": develop (orange), this branch (steelblue), clipped");
   plot.background_color("white").font_color("black");
   plot.add_fn(before, "orange");
   plot.add_fn(after, "steelblue");
   plot.write(file);
   std::cout << "== " << file << " [" << a << ", " << b << "]\n" << plot.summary() << "\n";
}

template <class T>
void all(std::string const& name, T u)
{
   using boost::math::normal_distribution;
   auto p = [](PreciseReal const& x) { return ref_logsf(PreciseReal(-x)); };
   auto q = [](PreciseReal const& x) { return ref_logsf(x); };
   auto p_before = [](T x) { return logcdf_before(x); };
   auto q_before = [](T x) { return logsf_before(x); };
   auto p_after = [](T x) { return logcdf(normal_distribution<T>(0, 1), x); };
   auto q_after = [](T x) { return logcdf(complement(normal_distribution<T>(0, 1), x)); };
   draw<T>(p, p_before, p_after, -u * 3 / 2, T(0), 6, false, "logcdf(normal, x), " + name, "logcdf_lower_" + name + ".svg");
   draw<T>(p, p_before, p_after, T(0), T(8), 100, false, "logcdf(normal, x), " + name, "logcdf_upper_" + name + ".svg");
   draw<T>(q, q_before, q_after, T(1), T(1e9), 6, true, "logcdf(complement(normal, x)), " + name, "logcdf_complement_" + name + ".svg");
}

int main()
{
   all<float>("float", 14.2f);
   all<double>("double", 38.5);
   all<long double>("long_double", 150.9L);
}
