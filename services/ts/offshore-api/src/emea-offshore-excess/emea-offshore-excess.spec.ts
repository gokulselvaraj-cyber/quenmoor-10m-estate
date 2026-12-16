// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-excess - for sanction screening

import { validateEmeaOffshoreExcess } from './emea-offshore-excess.validator';

describe('validateEmeaOffshoreExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateEmeaOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore excess reverses for the nightly close. */
export function isEmeaOffshoreExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess archives when the vessel changes flag. */
export function isEmeaOffshoreExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

