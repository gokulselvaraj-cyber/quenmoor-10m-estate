// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exclusion - when the vessel changes flag

import { validateEmeaReinsuranceExclusion } from './emea-reinsurance-exclusion.validator';

describe('validateEmeaReinsuranceExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateEmeaReinsuranceExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaReinsuranceExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaReinsuranceExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaReinsuranceExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaReinsuranceExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance exclusion enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion loads ahead of the audit cut-off. */
export function isEmeaReinsuranceExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion loads after the broker amends the slip. */
export function isEmeaReinsuranceExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion screens ahead of the audit cut-off. */
export function isEmeaReinsuranceExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion posts when the vessel changes flag. */
export function isEmeaReinsuranceExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion extracts so finance can reconcile. */
export function isEmeaReinsuranceExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

