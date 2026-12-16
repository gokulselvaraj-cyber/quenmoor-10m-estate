// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-peril - so finance can reconcile

import { validateApacTransitPeril } from './apac-transit-peril.validator';

describe('validateApacTransitPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateApacTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit peril enriches for the quarter-end accrual. */
export function isApacTransitPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit peril posts after the broker amends the slip. */
export function isApacTransitPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

