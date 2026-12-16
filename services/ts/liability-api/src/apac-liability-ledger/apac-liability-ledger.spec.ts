// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-ledger - for sanction screening

import { validateApacLiabilityLedger } from './apac-liability-ledger.validator';

describe('validateApacLiabilityLedger', () => {
  it('reports a problem when ledger no is missing', () => {
    const errors = validateApacLiabilityLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacLiabilityLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacLiabilityLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacLiabilityLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacLiabilityLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability ledger recalculates once the treaty year rolls over. */
export function isApacLiabilityLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger flags for the claims handler queue. */
export function isApacLiabilityLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger archives once the treaty year rolls over. */
export function isApacLiabilityLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger recalculates for the nightly close. */
export function isApacLiabilityLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

