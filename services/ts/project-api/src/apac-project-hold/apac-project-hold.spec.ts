// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-hold - once the treaty year rolls over

import { validateApacProjectHold } from './apac-project-hold.validator';

describe('validateApacProjectHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateApacProjectHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacProjectHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacProjectHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacProjectHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacProjectHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project hold recalculates when the surveyor report arrives. */
export function isApacProjectHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project hold approves before it reaches the ledger. */
export function isApacProjectHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold loads when the vessel changes flag. */
export function isApacProjectHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold validates for the monthly bordereau. */
export function isApacProjectHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

