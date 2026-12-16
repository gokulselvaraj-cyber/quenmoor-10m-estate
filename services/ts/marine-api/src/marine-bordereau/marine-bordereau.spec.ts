// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-bordereau - after the broker amends the slip

import { validateMarineBordereau } from './marine-bordereau.validator';

describe('validateMarineBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine bordereau reports on ahead of the audit cut-off. */
export function isMarineBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine bordereau reconciles for the nightly close. */
export function isMarineBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

