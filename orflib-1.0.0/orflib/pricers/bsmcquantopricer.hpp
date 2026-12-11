/**
@file  bsmcquantopricer.hpp
@brief Monte Carlo pricer for quanto options in the Black Scholes model
*/
#pragma once

#include <orflib/pricers/bsmcpricer.hpp>

BEGIN_NAMESPACE(orf)

/** Monte Carlo pricer for quanto options in the Black-Scholes model.
    The asset is simulated in the payoff (domestic) currency measure with drift
      r_f - q + rho * sigma_S * sigma_Q,
    where r_f comes from the growth yield curve.
    Cash flows are discounted with the discount yield curve (r_d).
*/
class BsMcQuantoPricer : public BsMcPricer
{
public:
  /** Initializing ctor */
  BsMcQuantoPricer(SPtrProduct prod,
                   SPtrYieldCurve discYieldCurve,
                   SPtrYieldCurve growthYieldCurve,
                   double divYield,
                   SPtrVolatilityTermStructure assetVol,
                   double fxVol,
                   double correl,
                   double spot,
                   McParams mcparams);

private:
  SPtrYieldCurve growthyc_;  // the asset (foreign) currency yield curve, drives the growth
  double fxvol_;             // the FX volatility
  double correl_;            // the asset-FX correlation
};

END_NAMESPACE(orf)