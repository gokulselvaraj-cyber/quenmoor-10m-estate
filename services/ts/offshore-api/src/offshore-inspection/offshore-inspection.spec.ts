// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-inspection - once the treaty year rolls over

import { validateOffshoreInspection } from './offshore-inspection.validator';

describe('validateOffshoreInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore inspection reconciles after the broker amends the slip. */
export function isOffshoreInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection loads for sanction screening. */
export function isOffshoreInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection reconciles before it reaches the ledger. */
export function isOffshoreInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore inspection flags once the treaty year rolls over. */
export function isOffshoreInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore inspection validates so finance can reconcile. */
export function isOffshoreInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

