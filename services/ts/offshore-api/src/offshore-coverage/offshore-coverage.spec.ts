// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-coverage - for sanction screening

import { validateOffshoreCoverage } from './offshore-coverage.validator';

describe('validateOffshoreCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateOffshoreCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateOffshoreCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateOffshoreCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateOffshoreCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateOffshoreCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore coverage recalculates for the quarter-end accrual. */
export function isOffshoreCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore coverage loads for the claims handler queue. */
export function isOffshoreCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore coverage reverses for the nightly close. */
export function isOffshoreCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

