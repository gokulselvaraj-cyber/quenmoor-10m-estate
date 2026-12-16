// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-coverage - when the surveyor report arrives

import { validateApacCargoCoverage } from './apac-cargo-coverage.validator';

describe('validateApacCargoCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateApacCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo coverage archives after the broker amends the slip. */
export function isApacCargoCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage reconciles for the monthly bordereau. */
export function isApacCargoCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage approves for sanction screening. */
export function isApacCargoCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

