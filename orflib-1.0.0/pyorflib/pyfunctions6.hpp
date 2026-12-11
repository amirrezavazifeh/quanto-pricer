/**
@file  pyfunctions6.hpp
@brief Implementation of Python callable functions for quanto options (Final Project 2)
*/
#pragma once

#include <pyorflib/pyutils.hpp>
#include <orflib/defines.hpp>
#include <orflib/market/market.hpp>
#include <orflib/pricers/simplepricers.hpp>
#include <orflib/products/europeancallput.hpp>
#include <orflib/pricers/bsmcquantopricer.hpp>
#include <orflib/math/stats/meanvarcalculator.hpp>
#include <orflib/methods/pde/pde1dsolver.hpp>
#include <cmath>
#include <string>

/** helper: reads a yield curve name and returns the curve from the market */
static orf::SPtrYieldCurve pyGetYieldCurve(PyObject* pyName)
{
  std::string name = asString(pyName);
  orf::SPtrYieldCurve spyc = orf::market().yieldCurves().get(name);
  ORF_ASSERT(spyc, "error: yield curve " + name + " not found");
  return spyc;
}

/** helper: reads a volatility, either a number or the name of a term structure */
static orf::SPtrVolatilityTermStructure pyGetVolatility(PyObject* pyVol, double timeToExp)
{
  orf::SPtrVolatilityTermStructure spvol;
  if (isString(pyVol)) {
    std::string volname = asString(pyVol);
    spvol = orf::market().volatilities().get(volname);
    ORF_ASSERT(spvol, "error: volatility curve " + volname + " not found");
  }
  else {
    double vol = asDouble(pyVol);
    spvol.reset(new orf::VolatilityTermStructure(&timeToExp, &timeToExp + 1, &vol, &vol + 1));
  }
  return spvol;
}

static
PyObject*  pyOrfQEuroBS(PyObject* pyDummy, PyObject* pyArgs)
{
PY_BEGIN;

  PyObject* pyPayoffType(NULL);
  PyObject* pySpot(NULL);
  PyObject* pyStrike(NULL);
  PyObject* pyTimeToExp(NULL);
  PyObject* pyDiscRate(NULL);
  PyObject* pyGrowthRate(NULL);
  PyObject* pyDivYield(NULL);
  PyObject* pyAssetVol(NULL);
  PyObject* pyFxVol(NULL);
  PyObject* pyCorrel(NULL);

  if (!PyArg_ParseTuple(pyArgs, "OOOOOOOOOO", &pyPayoffType, &pySpot, &pyStrike,
    &pyTimeToExp, &pyDiscRate, &pyGrowthRate, &pyDivYield, &pyAssetVol, &pyFxVol, &pyCorrel))
    return NULL;

  int payoffType = asInt(pyPayoffType);
  double spot = asDouble(pySpot);
  double strike = asDouble(pyStrike);
  double timeToExp = asDouble(pyTimeToExp);
  double discRate = asDouble(pyDiscRate);
  double growthRate = asDouble(pyGrowthRate);
  double divYield = asDouble(pyDivYield);
  double assetVol = asDouble(pyAssetVol);
  double fxVol = asDouble(pyFxVol);
  double correl = asDouble(pyCorrel);

  double price = orf::quantoEuropeanOptionBS(payoffType, spot, strike, timeToExp,
    discRate, growthRate, divYield, assetVol, fxVol, correl);

  return asPyScalar(price);
PY_END;
}

static
PyObject*  pyOrfQEuroBSMC(PyObject* pyDummy, PyObject* pyArgs)
{
PY_BEGIN;

  PyObject* pyPayoffType(NULL);
  PyObject* pyStrike(NULL);
  PyObject* pyTimeToExp(NULL);
  PyObject* pySpot(NULL);
  PyObject* pyDiscountCrv(NULL);
  PyObject* pyGrowthCrv(NULL);
  PyObject* pyDivYield(NULL);
  PyObject* pyVolatility(NULL);
  PyObject* pyFxVol(NULL);
  PyObject* pyCorrel(NULL);
  PyObject* pyMcParams(NULL);
  PyObject* pyNPaths(NULL);

  if (!PyArg_ParseTuple(pyArgs, "OOOOOOOOOOOO", &pyPayoffType, &pyStrike, &pyTimeToExp,
    &pySpot, &pyDiscountCrv, &pyGrowthCrv, &pyDivYield, &pyVolatility, &pyFxVol, &pyCorrel,
    &pyMcParams, &pyNPaths))
    return NULL;

  int payoffType = asInt(pyPayoffType);
  double strike = asDouble(pyStrike);
  double timeToExp = asDouble(pyTimeToExp);
  double spot = asDouble(pySpot);
  orf::SPtrYieldCurve spdiscyc = pyGetYieldCurve(pyDiscountCrv);
  orf::SPtrYieldCurve spgrowthyc = pyGetYieldCurve(pyGrowthCrv);
  double divYield = asDouble(pyDivYield);
  orf::SPtrVolatilityTermStructure spvol = pyGetVolatility(pyVolatility, timeToExp);
  double fxVol = asDouble(pyFxVol);
  double correl = asDouble(pyCorrel);
  orf::McParams mcparams = asMcParams(pyMcParams);
  unsigned long npaths = asInt(pyNPaths);

  // create the product
  orf::SPtrProduct spprod(new orf::EuropeanCallPut(payoffType, strike, timeToExp));
  // create the pricer
  orf::BsMcQuantoPricer pricer(spprod, spdiscyc, spgrowthyc, divYield, spvol,
    fxVol, correl, spot, mcparams);
  // create the statistics calculator and run the simulation
  orf::MeanVarCalculator<double *> sc(pricer.nVariables());
  pricer.simulate(sc, npaths);
  // read out results
  orf::Matrix const& results = sc.results();
  size_t nsamples = sc.nSamples();
  double mean = results(0, 0);
  double stderror = std::sqrt(results(1, 0) / nsamples);

  PyObject* ret = PyDict_New();
  PyDict_SetItem(ret, asPyScalar("Mean"), asPyScalar(mean));
  PyDict_SetItem(ret, asPyScalar("StdErr"), asPyScalar(stderror));
  return ret;

PY_END;
}

static
PyObject*  pyOrfQEuroBSPDE(PyObject* pyDummy, PyObject* pyArgs)
{
PY_BEGIN;

  PyObject* pyPayoffType(NULL);
  PyObject* pyStrike(NULL);
  PyObject* pyTimeToExp(NULL);
  PyObject* pySpot(NULL);
  PyObject* pyDiscountCrv(NULL);
  PyObject* pyGrowthCrv(NULL);
  PyObject* pyDivYield(NULL);
  PyObject* pyVolatility(NULL);
  PyObject* pyFxVol(NULL);
  PyObject* pyCorrel(NULL);
  PyObject* pyPdeParams(NULL);
  PyObject* pyAllResults(NULL);

  if (!PyArg_ParseTuple(pyArgs, "OOOOOOOOOOOO", &pyPayoffType, &pyStrike, &pyTimeToExp,
    &pySpot, &pyDiscountCrv, &pyGrowthCrv, &pyDivYield, &pyVolatility, &pyFxVol, &pyCorrel,
    &pyPdeParams, &pyAllResults))
    return NULL;

  int payoffType = asInt(pyPayoffType);
  double strike = asDouble(pyStrike);
  double timeToExp = asDouble(pyTimeToExp);
  double spot = asDouble(pySpot);
  orf::SPtrYieldCurve spdiscyc = pyGetYieldCurve(pyDiscountCrv);
  orf::SPtrYieldCurve spgrowthyc = pyGetYieldCurve(pyGrowthCrv);
  double divYield = asDouble(pyDivYield);
  orf::SPtrVolatilityTermStructure spvol = pyGetVolatility(pyVolatility, timeToExp);
  double fxVol = asDouble(pyFxVol);
  double correl = asDouble(pyCorrel);
  orf::PdeParams pdeparams = asPdeParams(pyPdeParams);
  bool allresults = asBool(pyAllResults);

  // create the product
  orf::SPtrProduct spprod(new orf::EuropeanCallPut(payoffType, strike, timeToExp));
  // create the quanto PDE solver and solve
  orf::Pde1DResults results;
  orf::Pde1DSolver solver(spprod, spdiscyc, spgrowthyc, spot, divYield, spvol,
    fxVol, correl, results, allresults);
  solver.solve(pdeparams);

  // write results
  PyObject* ret = PyDict_New();
  PyDict_SetItem(ret, asPyScalar("Price"), asPyScalar(results.prices[0]));

  if (allresults) {
    orf::Vector spots;
    results.getSpotAxis(0, spots);
    orf::Matrix values(results.times.size(), results.values.front().size());
    for (size_t i = 0; i < results.times.size(); ++i)
      for (size_t j = 0; j < results.values.front().size(); ++j)
        values(i, j) = results.values[i](j, 0);

    PyDict_SetItem(ret, asPyScalar("Times"), asNumpy(results.times));
    PyDict_SetItem(ret, asPyScalar("Spots"), asNumpy(spots));
    PyDict_SetItem(ret, asPyScalar("Values"), asNumpy(values));
  }
  return ret;

PY_END;
}