#include <boost/math/distributions/pareto.hpp>
#include <boost/math/tools/ulps_plot.hpp>
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <boost/multiprecision/cpp_dec_float.hpp>
#include <cstdio>
#include <cmath>
using boost::multiprecision::cpp_bin_float_50;
double before_d(double x);
float before_f(float x);
template <class T> T after(T x) { return logcdf(complement(boost::math::pareto_distribution<T>(3, 3), x)); }
template <class T> void run(T (*before)(T), double a, double b, const char* name)
{
   auto precise = [](cpp_bin_float_50 const& x) { return cpp_bin_float_50(-3 * log(x / 3)); };
   auto plot = boost::math::tools::ulps_plot<decltype(precise), cpp_bin_float_50, T>(precise, static_cast<T>(a), static_cast<T>(b), 2000);
   plot.clip(20).width(900).title(std::string(name) + ": develop (orange), this branch (steelblue)");
   plot.add_fn(before, "orange");
   plot.add_fn(after<T>, "steelblue");
   plot.write(std::string(name) + ".svg");
   double mb = 0, ma = 0; int ninf = 0;
   for (int i = 1; i <= 200000; ++i)
   {
      T x = static_cast<T>(a + (b - a) * i / 200000);
      cpp_bin_float_50 r = precise(cpp_bin_float_50(x));
      T rc = static_cast<T>(r);
      double ulp = std::nextafter(std::abs(rc), std::numeric_limits<T>::infinity()) - std::abs(rc);
      T vb = before(x), va = after<T>(x);
      if (std::isfinite(vb)) mb = std::max(mb, std::abs(static_cast<double>(cpp_bin_float_50(vb) - r)) / ulp); else ++ninf;
      ma = std::max(ma, std::abs(static_cast<double>(cpp_bin_float_50(va) - r)) / ulp);
   }
   std::printf("%s [%g, %g]: develop max %g ULP (%d non-finite), branch max %g ULP\n", name, a, b, mb, ninf, ma);
}
template <class T> void mp()
{
   for (const char* x : {"3.0000001", "5", "7", "1e200"})
      std::printf("mp %s %s\n", x, T(logcdf(complement(boost::math::pareto_distribution<T>(3, 3), T(x)))).str(30).c_str());
}
int main()
{
   run<double>(before_d, 3, 6, "double_near");
   run<double>(before_d, 6, 1e6, "double_far");
   run<double>(before_d, 1e100, 1e120, "double_underflow");
   run<float>(before_f, 3, 6, "float_near");
   run<float>(before_f, 6, 1e6, "float_far");
   run<float>(before_f, 1e12, 1e18, "float_underflow");
   mp<cpp_bin_float_50>();
   mp<boost::multiprecision::cpp_dec_float_50>();
   std::printf("logpdf now %g\n", std::log(pdf(boost::math::pareto(1e-10, 0.3), 1e250)));
   for (double x : {1 + 1e-12, 1 + 1e-6})
      std::printf("lower logcdf(pareto(1,3), 1+%g) = %.17g ref %.17g\n", x - 1, logcdf(boost::math::pareto(1, 3), x),
         static_cast<double>(log(1 - pow(cpp_bin_float_50(x), -3))));
}
