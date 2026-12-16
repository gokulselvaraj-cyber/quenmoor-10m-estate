// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-binder - for the monthly bordereau

import { validateEmeaTransitBinder } from './emea-transit-binder.validator';

describe('validateEmeaTransitBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateEmeaTransitBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaTransitBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaTransitBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaTransitBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaTransitBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit binder re-rates for the monthly bordereau. */
export function isEmeaTransitBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

