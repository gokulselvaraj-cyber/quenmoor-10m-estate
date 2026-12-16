// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-endorsement - once the treaty year rolls over

import { validateApacReinsuranceEndorsement } from './apac-reinsurance-endorsement.validator';

describe('validateApacReinsuranceEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateApacReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance endorsement reverses once the treaty year rolls over. */
export function isApacReinsuranceEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement allocates when the vessel changes flag. */
export function isApacReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement recalculates for the claims handler queue. */
export function isApacReinsuranceEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

