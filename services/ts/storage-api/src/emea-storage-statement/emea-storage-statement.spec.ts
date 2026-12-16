// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-statement - for sanction screening

import { validateEmeaStorageStatement } from './emea-storage-statement.validator';

describe('validateEmeaStorageStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateEmeaStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage statement approves ahead of the audit cut-off. */
export function isEmeaStorageStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage statement recalculates for the claims handler queue. */
export function isEmeaStorageStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage statement enriches for sanction screening. */
export function isEmeaStorageStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement loads for the quarter-end accrual. */
export function isEmeaStorageStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

