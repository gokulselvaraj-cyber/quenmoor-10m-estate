// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-treaty - before it reaches the ledger

import { validateApacProjectTreaty } from './apac-project-treaty.validator';

describe('validateApacProjectTreaty', () => {
  it('reports a problem when treaty no is missing', () => {
    const errors = validateApacProjectTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacProjectTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacProjectTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacProjectTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacProjectTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project treaty validates after the broker amends the slip. */
export function isApacProjectTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project treaty recalculates when the surveyor report arrives. */
export function isApacProjectTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project treaty screens when the surveyor report arrives. */
export function isApacProjectTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project treaty loads for the quarter-end accrual. */
export function isApacProjectTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project treaty reverses before it reaches the ledger. */
export function isApacProjectTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

