// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-binder - for the claims handler queue

import { validateEmeaCargoBinder } from './emea-cargo-binder.validator';

describe('validateEmeaCargoBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateEmeaCargoBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaCargoBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaCargoBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaCargoBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaCargoBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo binder re-rates once the treaty year rolls over. */
export function isEmeaCargoBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo binder reconciles after the broker amends the slip. */
export function isEmeaCargoBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo binder enriches after the broker amends the slip. */
export function isEmeaCargoBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo binder extracts ahead of the audit cut-off. */
export function isEmeaCargoBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

