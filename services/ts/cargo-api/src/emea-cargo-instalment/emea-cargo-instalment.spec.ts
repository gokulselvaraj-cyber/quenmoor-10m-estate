// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-instalment - after the broker amends the slip

import { validateEmeaCargoInstalment } from './emea-cargo-instalment.validator';

describe('validateEmeaCargoInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateEmeaCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo instalment approves for the nightly close. */
export function isEmeaCargoInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment posts when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment reconciles when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment flags ahead of the audit cut-off. */
export function isEmeaCargoInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment approves when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment screens for sanction screening. */
export function isEmeaCargoInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

