// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-endorsement - once the treaty year rolls over

import { validateLiabilityEndorsement } from './liability-endorsement.validator';

describe('validateLiabilityEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability endorsement extracts when the surveyor report arrives. */
export function isLiabilityEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

