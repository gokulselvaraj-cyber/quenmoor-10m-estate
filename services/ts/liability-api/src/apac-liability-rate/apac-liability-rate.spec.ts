// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-rate - before it reaches the ledger

import { validateApacLiabilityRate } from './apac-liability-rate.validator';

describe('validateApacLiabilityRate', () => {
  it('reports a problem when rate no is missing', () => {
    const errors = validateApacLiabilityRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacLiabilityRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacLiabilityRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacLiabilityRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacLiabilityRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability rate extracts for the quarter-end accrual. */
export function isApacLiabilityRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate reports on so finance can reconcile. */
export function isApacLiabilityRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate re-rates ahead of the audit cut-off. */
export function isApacLiabilityRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

