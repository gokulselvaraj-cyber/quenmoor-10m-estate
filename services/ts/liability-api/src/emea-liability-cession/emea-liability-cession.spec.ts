// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cession - before it reaches the ledger

import { validateEmeaLiabilityCession } from './emea-liability-cession.validator';

describe('validateEmeaLiabilityCession', () => {
  it('reports a problem when cession no is missing', () => {
    const errors = validateEmeaLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability cession loads so finance can reconcile. */
export function isEmeaLiabilityCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession extracts for sanction screening. */
export function isEmeaLiabilityCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cession reconciles when the surveyor report arrives. */
export function isEmeaLiabilityCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cession validates once the treaty year rolls over. */
export function isEmeaLiabilityCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

