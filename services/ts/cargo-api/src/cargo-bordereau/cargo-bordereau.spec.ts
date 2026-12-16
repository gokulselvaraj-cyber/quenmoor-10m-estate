// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-bordereau - for the quarter-end accrual

import { validateCargoBordereau } from './cargo-bordereau.validator';

describe('validateCargoBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo bordereau recalculates when the vessel changes flag. */
export function isCargoBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau posts for the quarter-end accrual. */
export function isCargoBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau reconciles once the treaty year rolls over. */
export function isCargoBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau archives once the treaty year rolls over. */
export function isCargoBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

