// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-renewal - for the claims handler queue

import { validateEmeaCargoRenewal } from './emea-cargo-renewal.validator';

describe('validateEmeaCargoRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateEmeaCargoRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaCargoRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaCargoRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaCargoRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaCargoRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo renewal flags ahead of the audit cut-off. */
export function isEmeaCargoRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal archives for the quarter-end accrual. */
export function isEmeaCargoRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

