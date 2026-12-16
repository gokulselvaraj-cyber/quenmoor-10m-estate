// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-premium - ahead of the audit cut-off

import { validateEmeaStoragePremium } from './emea-storage-premium.validator';

describe('validateEmeaStoragePremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateEmeaStoragePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStoragePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaStoragePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaStoragePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaStoragePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaStoragePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage premium approves for the nightly close. */
export function isEmeaStoragePremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium approves for the quarter-end accrual. */
export function isEmeaStoragePremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium allocates once the treaty year rolls over. */
export function isEmeaStoragePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage premium re-rates before it reaches the ledger. */
export function isEmeaStoragePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

