// ULPs plots of logcdf(complement(rayleigh(3), x)): develop (orange) and this branch (steelblue).
// Reference: the closed form -(x / 3)^2 / 2 in cpp_bin_float_50.
#include <boost/math/distributions/rayleigh.hpp>
#include <boost/math/tools/ulps_plot.hpp>
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <iostream>
using P = boost::multiprecision::cpp_bin_float_50;
float before_q(float); double before_q(double); long double before_q(long double);

template <class T> void run(std::string const& name, T a, T b)
{
   auto ref = [](P const& x) { return P(-x * x / 18); };
   auto before = [](T x) { return before_q(x); };
   auto after = [](T x) { return logcdf(complement(boost::math::rayleigh_distribution<T>(3), x)); };
   auto plot = boost::math::tools::ulps_plot<decltype(ref), P, T>(ref, a, b, 2500);
   plot.clip(6).width(900).title("rayleigh(3), " + name + ": develop (orange), this branch (steelblue)");
   plot.background_color("white").font_color("black");
   plot.add_fn(before, "orange");
   plot.add_fn(after, "steelblue");
   plot.write(name + ".svg");
   std::cout << name << " [" << a << ", " << b << "]\n" << plot.summary() << std::endl;
}
template <class T> void all(std::string const& name)
{
   using std::sqrt;
   run<T>(name + "_ordinary", T(0.01L), T(60));
   // ulps_plot::write throws std::invalid_argument for long double this close to overflow:
   if (std::numeric_limits<T>::max_exponent > 1024) return;
   run<T>(name + "_near_overflow", sqrt((std::numeric_limits<T>::max)()), T(4.24L) * sqrt((std::numeric_limits<T>::max)()));
}
int main() { all<float>("float"); all<double>("double"); all<long double>("long_double"); }
