// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-surveyor - so finance can reconcile

import { validateApacStorageSurveyor } from './apac-storage-surveyor.validator';

describe('validateApacStorageSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateApacStorageSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacStorageSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacStorageSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacStorageSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacStorageSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage surveyor extracts ahead of the audit cut-off. */
export function isApacStorageSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reverses for the quarter-end accrual. */
export function isApacStorageSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reports on once the treaty year rolls over. */
export function isApacStorageSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

