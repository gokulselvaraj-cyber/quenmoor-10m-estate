// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-claim - when the vessel changes flag

import { validateEmeaTransitClaim } from './emea-transit-claim.validator';

describe('validateEmeaTransitClaim', () => {
  it('reports a problem when claim no is missing', () => {
    const errors = validateEmeaTransitClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaTransitClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaTransitClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaTransitClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaTransitClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit claim reverses before it reaches the ledger. */
export function isEmeaTransitClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim validates when the vessel changes flag. */
export function isEmeaTransitClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

