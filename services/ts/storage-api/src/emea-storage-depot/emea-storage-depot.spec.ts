// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-depot - for the quarter-end accrual

import { validateEmeaStorageDepot } from './emea-storage-depot.validator';

describe('validateEmeaStorageDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateEmeaStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage depot reconciles before it reaches the ledger. */
export function isEmeaStorageDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot enriches for the claims handler queue. */
export function isEmeaStorageDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot flags for the quarter-end accrual. */
export function isEmeaStorageDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot re-rates before it reaches the ledger. */
export function isEmeaStorageDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

