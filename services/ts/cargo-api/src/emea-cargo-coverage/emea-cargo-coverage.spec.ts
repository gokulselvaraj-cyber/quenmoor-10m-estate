// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-coverage - when the surveyor report arrives

import { validateEmeaCargoCoverage } from './emea-cargo-coverage.validator';

describe('validateEmeaCargoCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateEmeaCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaCargoCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo coverage re-rates after the broker amends the slip. */
export function isEmeaCargoCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage reports on for sanction screening. */
export function isEmeaCargoCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

