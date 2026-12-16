// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-exclusion - when the surveyor report arrives

import { validateApacOffshoreExclusion } from './apac-offshore-exclusion.validator';

describe('validateApacOffshoreExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateApacOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore exclusion extracts so finance can reconcile. */
export function isApacOffshoreExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion posts for sanction screening. */
export function isApacOffshoreExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion reconciles when the surveyor report arrives. */
export function isApacOffshoreExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion flags before it reaches the ledger. */
export function isApacOffshoreExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion allocates so finance can reconcile. */
export function isApacOffshoreExclusionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion enriches once the treaty year rolls over. */
export function isApacOffshoreExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion screens before it reaches the ledger. */
export function isApacOffshoreExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion posts when the surveyor report arrives. */
export function isApacOffshoreExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

