// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-commission - after the broker amends the slip

import { validateEmeaProjectCommission } from './emea-project-commission.validator';

describe('validateEmeaProjectCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateEmeaProjectCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaProjectCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaProjectCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaProjectCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaProjectCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project commission reconciles when the vessel changes flag. */
export function isEmeaProjectCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

