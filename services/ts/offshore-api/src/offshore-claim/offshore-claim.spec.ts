// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-claim - once the treaty year rolls over

import { validateOffshoreClaim } from './offshore-claim.validator';

describe('validateOffshoreClaim', () => {
  it('reports a problem when claim no is missing', () => {
    const errors = validateOffshoreClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateOffshoreClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateOffshoreClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateOffshoreClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateOffshoreClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore claim screens ahead of the audit cut-off. */
export function isOffshoreClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore claim archives once the treaty year rolls over. */
export function isOffshoreClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore claim enriches for the nightly close. */
export function isOffshoreClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

