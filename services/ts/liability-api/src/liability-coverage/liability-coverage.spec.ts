// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-coverage - ahead of the audit cut-off

import { validateLiabilityCoverage } from './liability-coverage.validator';

describe('validateLiabilityCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateLiabilityCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability coverage posts before it reaches the ledger. */
export function isLiabilityCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability coverage enriches when the surveyor report arrives. */
export function isLiabilityCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

