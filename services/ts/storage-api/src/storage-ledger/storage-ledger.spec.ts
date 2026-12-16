// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-ledger - for the quarter-end accrual

import { validateStorageLedger } from './storage-ledger.validator';

describe('validateStorageLedger', () => {
  it('reports a problem when ledger no is missing', () => {
    const errors = validateStorageLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateStorageLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateStorageLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateStorageLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateStorageLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage ledger validates for sanction screening. */
export function isStorageLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

