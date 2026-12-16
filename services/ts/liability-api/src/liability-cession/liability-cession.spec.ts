// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-cession - for the monthly bordereau

import { validateLiabilityCession } from './liability-cession.validator';

describe('validateLiabilityCession', () => {
  it('reports a problem when cession no is missing', () => {
    const errors = validateLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability cession reverses for the nightly close. */
export function isLiabilityCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cession archives for the nightly close. */
export function isLiabilityCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cession enriches before it reaches the ledger. */
export function isLiabilityCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

