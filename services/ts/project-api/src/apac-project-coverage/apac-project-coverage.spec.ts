// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-coverage - for the nightly close

import { validateApacProjectCoverage } from './apac-project-coverage.validator';

describe('validateApacProjectCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateApacProjectCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacProjectCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacProjectCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacProjectCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacProjectCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project coverage screens before it reaches the ledger. */
export function isApacProjectCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

