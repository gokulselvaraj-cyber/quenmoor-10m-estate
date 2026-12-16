// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-allocation - once the treaty year rolls over

import { validateApacInlandAllocation } from './apac-inland-allocation.validator';

describe('validateApacInlandAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateApacInlandAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacInlandAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacInlandAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacInlandAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacInlandAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland allocation reverses before it reaches the ledger. */
export function isApacInlandAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation posts for the claims handler queue. */
export function isApacInlandAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland allocation screens so finance can reconcile. */
export function isApacInlandAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation reports on once the treaty year rolls over. */
export function isApacInlandAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

