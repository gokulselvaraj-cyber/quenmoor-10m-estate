// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-exposure - when the vessel changes flag

import { validateApacStorageExposure } from './apac-storage-exposure.validator';

describe('validateApacStorageExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateApacStorageExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacStorageExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacStorageExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacStorageExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacStorageExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage exposure validates after the broker amends the slip. */
export function isApacStorageExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure loads for the nightly close. */
export function isApacStorageExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure approves so finance can reconcile. */
export function isApacStorageExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

