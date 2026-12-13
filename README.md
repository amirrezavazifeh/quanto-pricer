# Quanto option pricer

**Live site:** https://amirrezavazifeh.github.io/quanto-pricer/

A one-page calculator that prices European **quanto** calls and puts three ways: closed form, Monte Carlo and
finite-difference PDE. A quanto option is written on an asset priced in one currency but pays out in another,
at a fixed exchange rate of 1. Built for ORF 531 (Computational Finance in C++, Princeton, Fall 2026), Final Project 2.

## What it does

Enter the contract (spot, strike, expiry), the rates (payoff-currency rate $`r_d`$, asset-currency rate $`r_f`$,
dividend yield $`q`$), the asset and FX volatilities $`\sigma_S`$ and $`\sigma_Q`$ and their correlation $`\rho`$,
then choose the Monte Carlo and PDE settings. The page shows:

- call and put prices from all three methods side by side, with the Monte Carlo standard error and the PDE error;
- the quanto forward, the modified dividend yield $`q' = r_d - r_f + q - \rho\,\sigma_S\sigma_Q`$, and a put–call parity check;
- price against correlation, and the PDE solution against spot.

Everything runs in the browser in under a second. There is no server and nothing to install.

## The model

The FX rate $`Q`$ is quoted as units of the asset currency per unit of the payoff currency. Under the
payoff-currency measure, the asset grows at $`r_f - q + \rho\,\sigma_S\sigma_Q`$ and cash flows are discounted
at $`r_d`$. The quanto forward is therefore

```math
F^Q = S_0 \, e^{\left(r_f - q + \rho\,\sigma_S \sigma_Q\right) T},
```

and the option value is a Black formula on this forward:

```math
V = \varphi \, e^{-r_d T} \left[\, F^Q \, N(\varphi d_1) - K \, N(\varphi d_2) \,\right],
\qquad
d_{1,2} = \frac{\ln\!\left(F^Q / K\right) \pm \tfrac{1}{2}\sigma_S^2 T}{\sigma_S \sqrt{T}},
```

with $`\varphi = +1`$ for a call and $`\varphi = -1`$ for a put. Equivalently, the quanto is a standard
Black–Scholes option with the dividend yield $`q`$ replaced by $`q'`$.

## How it relates to the C++ library

The project's pricers were written in C++ in the course library *orflib*: `quantoEuropeanOptionBS`, the
`BsMcQuantoPricer` class, and a quanto constructor for `Pde1DSolver`. GitHub Pages can only serve static files,
so `index.html` contains a line-by-line JavaScript port of the same algorithms: the same Mersenne Twister
generator and seed, the same log-spot grid, θ-scheme and boundary conditions. Compared with the compiled
library on four parameter sets:

| Method | Largest difference from the C++ |
|---|---|
| Closed form | 0 |
| PDE (Crank–Nicolson and fully implicit) | $`5 \times 10^{-12}`$ |
| Monte Carlo (same random numbers) | $`5 \times 10^{-15}`$ |

## Run it locally

Download `index.html` and open it in a browser. Prices work offline; the charts (Chart.js) and the font
(IBM Plex Sans) load from public CDNs.

## Credits and licence

- Pricing algorithms ported from *orflib*, the ORF 531 course library by Michael G. Sotiropoulos.
- Charts: [Chart.js](https://www.chartjs.org/) (MIT). Font: IBM Plex Sans (SIL Open Font License).
- `index.html` and this README are released under the licence in [`LICENSE`](LICENSE).
