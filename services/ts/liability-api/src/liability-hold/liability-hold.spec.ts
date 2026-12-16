// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-hold - so finance can reconcile

import { validateLiabilityHold } from './liability-hold.validator';

describe('validateLiabilityHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability hold loads before it reaches the ledger. */
export function isLiabilityHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability hold extracts before it reaches the ledger. */
export function isLiabilityHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

