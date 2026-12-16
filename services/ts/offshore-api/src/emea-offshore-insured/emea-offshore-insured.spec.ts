// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-insured - for the nightly close

import { validateEmeaOffshoreInsured } from './emea-offshore-insured.validator';

describe('validateEmeaOffshoreInsured', () => {
  it('reports a problem when insured no is missing', () => {
    const errors = validateEmeaOffshoreInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaOffshoreInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaOffshoreInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaOffshoreInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaOffshoreInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore insured loads before it reaches the ledger. */
export function isEmeaOffshoreInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured validates when the vessel changes flag. */
export function isEmeaOffshoreInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore insured extracts for sanction screening. */
export function isEmeaOffshoreInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore insured extracts when the surveyor report arrives. */
export function isEmeaOffshoreInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore insured reconciles once the treaty year rolls over. */
export function isEmeaOffshoreInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

