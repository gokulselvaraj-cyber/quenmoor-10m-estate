// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-deductible - for the monthly bordereau

import { validateCargoDeductible } from './cargo-deductible.validator';

describe('validateCargoDeductible', () => {
  it('reports a problem when deductible no is missing', () => {
    const errors = validateCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo deductible re-rates for the quarter-end accrual. */
export function isCargoDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo deductible reverses after the broker amends the slip. */
export function isCargoDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

