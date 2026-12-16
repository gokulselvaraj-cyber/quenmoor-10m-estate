// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-inspection - for the claims handler queue

import { validateApacStorageInspection } from './apac-storage-inspection.validator';

describe('validateApacStorageInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateApacStorageInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacStorageInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacStorageInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacStorageInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacStorageInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage inspection recalculates after the broker amends the slip. */
export function isApacStorageInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage inspection re-rates when the surveyor report arrives. */
export function isApacStorageInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection reverses for the claims handler queue. */
export function isApacStorageInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage inspection screens before it reaches the ledger. */
export function isApacStorageInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

