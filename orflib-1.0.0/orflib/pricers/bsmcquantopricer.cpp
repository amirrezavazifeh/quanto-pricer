/**
@file  bsmcquantopricer.cpp
@brief Implementation of the BsMcQuantoPricer class
*/

#include <orflib/pricers/bsmcquantopricer.hpp>
#include <cmath>

BEGIN_NAMESPACE(orf)

BsMcQuantoPricer::BsMcQuantoPricer(SPtrProduct prod,
                                   SPtrYieldCurve discYieldCurve,
                                   SPtrYieldCurve growthYieldCurve,
                                   double divYield,
                                   SPtrVolatilityTermStructure assetVol,
                                   double fxVol,
                                   double correl,
                                   double spot,
                                   McParams mcparams)
  // the base ctor sets up the path generator, the stdevs and
  // the discount factors from the discount (domestic) curve
  : BsMcPricer(prod, discYieldCurve, divYield, assetVol, spot, mcparams),
    growthyc_(growthYieldCurve), fxvol_(fxVol), correl_(correl)
{
  ORF_ASSERT(growthyc_, "BsMcQuantoPricer: growth yield curve is missing!");
  ORF_ASSERT(fxVol >= 0.0, "BsMcQuantoPricer: FX volatility must be non-negative!");
  ORF_ASSERT(correl >= -1.0 && correl <= 1.0, "BsMcQuantoPricer: correlation must be in [-1, 1]!");

  // Re-compute the drifts from time step to time step, using the
  // growth curve and the quanto adjustment
  Vector const& fixtimes = prod_->fixTimes();
  double t1 = 0.0;
  for (size_t i = 0; i < fixtimes.size(); ++i) {
    double t2 = fixtimes[i];
    double fwdvol = vol_->fwdVol(t1, t2);
    double var = fwdvol * fwdvol * (t2 - t1);
    double fwdrate = growthyc_->fwdRate(t1, t2);
    double quantoadj = correl_ * fwdvol * fxvol_;
    // foreign rate less yield plus quanto adjustment, plus convexity adjustment
    drifts_[i] = (fwdrate - divyld_ + quantoadj) * (t2 - t1) - 0.5 * var;
    t1 = t2;
  }
}

END_NAMESPACE(orf)