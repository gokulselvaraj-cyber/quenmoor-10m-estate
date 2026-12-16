// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-statement - when the surveyor report arrives

import { validateCargoStatement } from './cargo-statement.validator';

describe('validateCargoStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo statement archives so finance can reconcile. */
export function isCargoStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo statement archives after the broker amends the slip. */
export function isCargoStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo statement reports on ahead of the audit cut-off. */
export function isCargoStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

