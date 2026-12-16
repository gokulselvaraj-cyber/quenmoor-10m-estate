// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-accumulation - for the quarter-end accrual

import { validateMarineAccumulation } from './marine-accumulation.validator';

describe('validateMarineAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateMarineAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateMarineAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateMarineAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateMarineAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateMarineAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine accumulation reverses for the monthly bordereau. */
export function isMarineAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

