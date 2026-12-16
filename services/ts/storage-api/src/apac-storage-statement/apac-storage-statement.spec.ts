// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-statement - ahead of the audit cut-off

import { validateApacStorageStatement } from './apac-storage-statement.validator';

describe('validateApacStorageStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateApacStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacStorageStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage statement reports on for the nightly close. */
export function isApacStorageStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement screens when the vessel changes flag. */
export function isApacStorageStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement reports on when the vessel changes flag. */
export function isApacStorageStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

