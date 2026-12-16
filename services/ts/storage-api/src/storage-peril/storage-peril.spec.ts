// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-peril - once the treaty year rolls over

import { validateStoragePeril } from './storage-peril.validator';

describe('validateStoragePeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateStoragePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStoragePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateStoragePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateStoragePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateStoragePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateStoragePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage peril reconciles for the nightly close. */
export function isStoragePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage peril reverses for the claims handler queue. */
export function isStoragePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage peril screens when the surveyor report arrives. */
export function isStoragePerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

