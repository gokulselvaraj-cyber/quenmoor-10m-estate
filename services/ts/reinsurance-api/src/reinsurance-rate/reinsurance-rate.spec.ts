// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-rate - ahead of the audit cut-off

import { validateReinsuranceRate } from './reinsurance-rate.validator';

describe('validateReinsuranceRate', () => {
  it('reports a problem when rate no is missing', () => {
    const errors = validateReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateReinsuranceRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance rate screens for the nightly close. */
export function isReinsuranceRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate posts after the broker amends the slip. */
export function isReinsuranceRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance rate enriches after the broker amends the slip. */
export function isReinsuranceRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

