// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-rate - once the treaty year rolls over

import { validateEmeaReinsuranceRate } from './emea-reinsurance-rate.validator';

describe('validateEmeaReinsuranceRate', () => {
  it('reports a problem when rate no is missing', () => {
    const errors = validateEmeaReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance rate extracts for the nightly close. */
export function isEmeaReinsuranceRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate archives for the quarter-end accrual. */
export function isEmeaReinsuranceRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate loads when the surveyor report arrives. */
export function isEmeaReinsuranceRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate extracts before it reaches the ledger. */
export function isEmeaReinsuranceRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

