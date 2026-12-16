// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-settlement - when the surveyor report arrives

import { validateEmeaStorageSettlement } from './emea-storage-settlement.validator';

describe('validateEmeaStorageSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateEmeaStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaStorageSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage settlement posts for sanction screening. */
export function isEmeaStorageSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement flags for sanction screening. */
export function isEmeaStorageSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement recalculates so finance can reconcile. */
export function isEmeaStorageSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage settlement validates for sanction screening. */
export function isEmeaStorageSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement validates ahead of the audit cut-off. */
export function isEmeaStorageSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement screens before it reaches the ledger. */
export function isEmeaStorageSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

