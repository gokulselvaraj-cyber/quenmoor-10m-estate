// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-coverage - for the monthly bordereau

import { validateEmeaStorageCoverage } from './emea-storage-coverage.validator';

describe('validateEmeaStorageCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateEmeaStorageCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaStorageCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaStorageCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaStorageCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaStorageCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage coverage archives ahead of the audit cut-off. */
export function isEmeaStorageCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage coverage reconciles for the nightly close. */
export function isEmeaStorageCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage posts once the treaty year rolls over. */
export function isEmeaStorageCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage coverage enriches for the claims handler queue. */
export function isEmeaStorageCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

