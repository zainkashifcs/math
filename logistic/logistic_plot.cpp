// Compiled against the branch; linked with logistic_before.o
#include <boost/math/distributions/logistic.hpp>
#include <boost/math/tools/ulps_plot.hpp>
#include <boost/math/special_functions/ulp.hpp>
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <iostream>
#include <string>
using P = boost::multiprecision::cpp_bin_float_50;
float lower_before(float); double lower_before(double); long double lower_before(long double);
float upper_before(float); double upper_before(double); long double upper_before(long double);

// Closed form, independent of the library; the exponent range of P cannot overflow here.
P reference(P const& z) { using std::exp; using std::log;
   P e = exp(-z); return e < P(1e-20) ? P(-e + e * e / 2) : P(-log(1 + e)); }

template <class T, class Before, class After, class Ref>
void run(std::string const& name, T a, T b, Before before, After after, Ref ref)
{
   auto plot = boost::math::tools::ulps_plot<Ref, P, T>(ref, a, b, 2000);
   plot.clip(20).width(900).title(name + ": develop (orange), branch (steelblue), clipped at 20");
   plot.add_fn(before, "orange");
   plot.add_fn(after, "steelblue");
   plot.write(name + ".svg");
   P mb = 0, ma = 0;
   for (int i = 0; i <= 20000; ++i)
   {
      T x = a + (b - a) * i / 20000;
      P r = ref(P(x)); T c = static_cast<T>(r); if (c == 0) continue;
      P u = P(boost::math::ulp(c)); if (u < 0) u = -u;
      mb = (std::max)(mb, P(abs(P(before(x)) - r) / u));
      ma = (std::max)(ma, P(abs(P(after(x)) - r) / u));
   }
   std::cout << name << " [" << a << ", " << b << "] develop max " << mb.str(4) << " ULP, branch max " << ma.str(4) << " ULP\n";
}
template <class T> void all(std::string const& t, T L)
{
   auto lb = [](T x) { return lower_before(x); };
   auto ub = [](T x) { return upper_before(x); };
   auto la = [](T x) { return logcdf(boost::math::logistic_distribution<T>(0, 1), x); };
   auto ua = [](T x) { return logcdf(complement(boost::math::logistic_distribution<T>(0, 1), x)); };
   auto lr = [](P const& x) { return reference(x); };
   auto ur = [](P const& x) { return reference(P(-x)); };
   run<T>("logistic_logcdf_" + t, -L * 5 / 4, L * 5 / 4, lb, la, lr);
   run<T>("logistic_logcdf_complement_" + t, -L * 5 / 4, L * 5 / 4, ub, ua, ur);
}
int main() { all<float>("float", 88.f); all<double>("double", 709.); all<long double>("long_double", 11356.L); }
