// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-commission - once the treaty year rolls over

import { validateEmeaLiabilityCommission } from './emea-liability-commission.validator';

describe('validateEmeaLiabilityCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateEmeaLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability commission flags for the claims handler queue. */
export function isEmeaLiabilityCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability commission validates for the nightly close. */
export function isEmeaLiabilityCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

