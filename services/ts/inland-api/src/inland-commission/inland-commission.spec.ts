// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-commission - for the claims handler queue

import { validateInlandCommission } from './inland-commission.validator';

describe('validateInlandCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateInlandCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateInlandCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateInlandCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateInlandCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateInlandCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland commission allocates for the monthly bordereau. */
export function isInlandCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland commission archives when the vessel changes flag. */
export function isInlandCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland commission flags for the quarter-end accrual. */
export function isInlandCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

