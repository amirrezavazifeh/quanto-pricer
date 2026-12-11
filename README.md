# Quanto option pricer

**Live site:** https://amirrezavazifeh.github.io/quanto-pricer/

A one-page calculator that prices European **quanto** calls and puts three ways: closed form, Monte Carlo and
finite-difference PDE. A quanto option is written on an asset priced in one currency but pays out in another,
at a fixed exchange rate of 1. Built for ORF 531 (Computational Finance in C++, Princeton, Fall 2026), Final Project 2.

## What it does

Enter the contract (spot, strike, expiry), the rates (payoff currency r_d, asset currency r_f, dividend yield q),
the asset and FX volatilities and their correlation ρ, then choose the Monte Carlo and PDE settings. The page shows:

- call and put prices from all three methods side by side, with the Monte Carlo standard error and the PDE error;
- the quanto forward, the modified dividend yield q′ = r_d − r_f + q − ρσ_Sσ_Q, and a put–call parity check;
- price against correlation, and the PDE solution against spot.

Everything runs in the browser in under a second. There is no server and nothing to install.

## The model

In the payoff-currency measure the asset grows at r_f − q + ρσ_Sσ_Q and cash flows are discounted at r_d, so

F^Q = S₀ · exp((r_f − q + ρσ_Sσ_Q) T),   V = φ · e^(−r_d T) · [F^Q N(φd₁) − K N(φd₂)],

with φ = +1 for a call and −1 for a put. The FX rate Q is quoted as units of the asset currency per unit of the
payoff currency.

## How it relates to the C++ library

The project's pricers were written in C++ in the course library *orflib*: `quantoEuropeanOptionBS`, the
`BsMcQuantoPricer` class, and a quanto constructor for `Pde1DSolver`. GitHub Pages can only serve static files,
so `index.html` contains a line-by-line JavaScript port of the same algorithms: the same Mersenne Twister
generator and seed, the same log-spot grid, θ-scheme and boundary conditions. Compared with the compiled
library on four parameter sets:

| Method | Largest difference from the C++ |
|---|---|
| Closed form | 0 |
| PDE (Crank–Nicolson and fully implicit) | 5 × 10⁻¹² |
| Monte Carlo | 5 × 10⁻¹⁵ (same random numbers) |

## Run it locally

Download `index.html` and open it in a browser. Prices work offline; the charts (Chart.js) and the font
(IBM Plex Sans) load from public CDNs.

## Credits and licence

- Pricing algorithms ported from *orflib*, the ORF 531 course library by Michael G. Sotiropoulos.
- Charts: [Chart.js](https://www.chartjs.org/) (MIT). Font: IBM Plex Sans (SIL Open Font License).
- `index.html` and this README are released under the licence in [`LICENSE`](LICENSE).
