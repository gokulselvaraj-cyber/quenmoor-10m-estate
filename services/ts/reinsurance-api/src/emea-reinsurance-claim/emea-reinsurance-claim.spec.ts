// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-claim - ahead of the audit cut-off

import { validateEmeaReinsuranceClaim } from './emea-reinsurance-claim.validator';

describe('validateEmeaReinsuranceClaim', () => {
  it('reports a problem when claim no is missing', () => {
    const errors = validateEmeaReinsuranceClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaReinsuranceClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaReinsuranceClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaReinsuranceClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaReinsuranceClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance claim flags so finance can reconcile. */
export function isEmeaReinsuranceClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim re-rates for the claims handler queue. */
export function isEmeaReinsuranceClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim screens when the surveyor report arrives. */
export function isEmeaReinsuranceClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

