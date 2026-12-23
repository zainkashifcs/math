// Independent reference: log Phi(-t), Taylor (A&S 26.2.11) for |t|<3, Laplace's CF (A&S 26.2.14) beyond.
#pragma once
#include <boost/multiprecision/cpp_bin_float.hpp>
template <class R> R upper_tail_scaled(R t, int n){ R f=t; for(int k=n;k>0;--k) f=t+k/f; return 1/f; } // Mills
template <class R> R ref_logsf(R const& t)
{
   using std::log; using std::exp; using std::sqrt; using boost::multiprecision::log1p; using boost::multiprecision::fabs;
   const R l2pi = log(2*boost::math::constants::pi<R>());
   R a=fabs(t);
   if(a<3){
      R term=a,sum=a; for(int k=1;k<100000;++k){ term*=a*a/(2*k+1); sum+=term; if(term<sum*std::numeric_limits<R>::epsilon()) break; }
      R c=exp(-a*a/2-l2pi/2)*sum;
      return t>0 ? log(R(0.5)-c) : log(R(0.5)+c);
   }
   int n = a<6?6000:(a<12?1600:(a<40?500:120));
   R m=upper_tail_scaled(a,n);
   R L=-a*a/2-l2pi/2+log(m);
   return t>0? L : log1p(-exp(L));
}
