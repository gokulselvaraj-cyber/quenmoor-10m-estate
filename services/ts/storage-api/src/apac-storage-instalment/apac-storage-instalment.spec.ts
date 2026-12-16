// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-instalment - once the treaty year rolls over

import { validateApacStorageInstalment } from './apac-storage-instalment.validator';

describe('validateApacStorageInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateApacStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage instalment extracts for the claims handler queue. */
export function isApacStorageInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage instalment flags when the vessel changes flag. */
export function isApacStorageInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage instalment posts after the broker amends the slip. */
export function isApacStorageInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage instalment validates when the vessel changes flag. */
export function isApacStorageInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage instalment approves once the treaty year rolls over. */
export function isApacStorageInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

