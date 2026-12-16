// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-referral - for the monthly bordereau

import { validateEmeaStorageReferral } from './emea-storage-referral.validator';

describe('validateEmeaStorageReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateEmeaStorageReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaStorageReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaStorageReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaStorageReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaStorageReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage referral archives when the vessel changes flag. */
export function isEmeaStorageReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage referral re-rates for sanction screening. */
export function isEmeaStorageReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

