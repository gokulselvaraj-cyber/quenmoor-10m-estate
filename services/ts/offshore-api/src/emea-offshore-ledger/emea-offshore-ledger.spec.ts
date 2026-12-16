// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-ledger - for the nightly close

import { validateEmeaOffshoreLedger } from './emea-offshore-ledger.validator';

describe('validateEmeaOffshoreLedger', () => {
  it('reports a problem when ledger no is missing', () => {
    const errors = validateEmeaOffshoreLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaOffshoreLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaOffshoreLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaOffshoreLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaOffshoreLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore ledger allocates ahead of the audit cut-off. */
export function isEmeaOffshoreLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger re-rates when the surveyor report arrives. */
export function isEmeaOffshoreLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger recalculates for the quarter-end accrual. */
export function isEmeaOffshoreLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger reports on for the monthly bordereau. */
export function isEmeaOffshoreLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

