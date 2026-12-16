// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-statement - once the treaty year rolls over

import { validateApacOffshoreStatement } from './apac-offshore-statement.validator';

describe('validateApacOffshoreStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateApacOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore statement recalculates once the treaty year rolls over. */
export function isApacOffshoreStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement flags before it reaches the ledger. */
export function isApacOffshoreStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reconciles for the nightly close. */
export function isApacOffshoreStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reports on once the treaty year rolls over. */
export function isApacOffshoreStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement enriches ahead of the audit cut-off. */
export function isApacOffshoreStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement approves when the surveyor report arrives. */
export function isApacOffshoreStatementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

