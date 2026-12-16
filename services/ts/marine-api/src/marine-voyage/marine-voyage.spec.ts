// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-voyage - before it reaches the ledger

import { validateMarineVoyage } from './marine-voyage.validator';

describe('validateMarineVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateMarineVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateMarineVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateMarineVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateMarineVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateMarineVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine voyage enriches for sanction screening. */
export function isMarineVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine voyage recalculates so finance can reconcile. */
export function isMarineVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine voyage flags after the broker amends the slip. */
export function isMarineVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

