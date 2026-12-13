Project orflib
===============
15-Dec-2026

This repository contains the source code for the `orflib` quant library and its interfaces,
extended for ORF 531 Final Project 2 (Group 2): pricing European quanto options.

New functions:

- `qFwdPrice` - quanto forward price
- `qEuroBS` - closed form (Black-Scholes)
- `qEuroBSMC` - Monte Carlo (price and standard error)
- `qEuroBSPDE` - PDE (finite differences)

Examples are in `examples/Python/Group2-FinalProject.ipynb`.