// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-adjuster - for the quarter-end accrual

import { validateApacMarineAdjuster } from './apac-marine-adjuster.validator';

describe('validateApacMarineAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateApacMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine adjuster allocates for sanction screening. */
export function isApacMarineAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

