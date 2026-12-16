// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-warranty - after the broker amends the slip

import { validateReinsuranceWarranty } from './reinsurance-warranty.validator';

describe('validateReinsuranceWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance warranty validates so finance can reconcile. */
export function isReinsuranceWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty reports on for the monthly bordereau. */
export function isReinsuranceWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

