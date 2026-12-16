// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-coverage - for the claims handler queue

import { validateEmeaLiabilityCoverage } from './emea-liability-coverage.validator';

describe('validateEmeaLiabilityCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateEmeaLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability coverage reports on for the quarter-end accrual. */
export function isEmeaLiabilityCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability coverage re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage screens when the surveyor report arrives. */
export function isEmeaLiabilityCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage reconciles so finance can reconcile. */
export function isEmeaLiabilityCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

