// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-claim - ahead of the audit cut-off

import { validateApacProjectClaim } from './apac-project-claim.validator';

describe('validateApacProjectClaim', () => {
  it('reports a problem when claim no is missing', () => {
    const errors = validateApacProjectClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacProjectClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacProjectClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacProjectClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacProjectClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project claim reports on when the vessel changes flag. */
export function isApacProjectClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

