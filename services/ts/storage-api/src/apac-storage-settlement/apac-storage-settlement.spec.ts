// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-settlement - once the treaty year rolls over

import { validateApacStorageSettlement } from './apac-storage-settlement.validator';

describe('validateApacStorageSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateApacStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage settlement flags before it reaches the ledger. */
export function isApacStorageSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement enriches before it reaches the ledger. */
export function isApacStorageSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement recalculates for the quarter-end accrual. */
export function isApacStorageSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

