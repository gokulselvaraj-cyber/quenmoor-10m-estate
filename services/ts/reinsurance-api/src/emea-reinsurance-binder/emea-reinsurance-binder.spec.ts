// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-binder - for the quarter-end accrual

import { validateEmeaReinsuranceBinder } from './emea-reinsurance-binder.validator';

describe('validateEmeaReinsuranceBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateEmeaReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance binder re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder reconciles for the quarter-end accrual. */
export function isEmeaReinsuranceBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder archives for the claims handler queue. */
export function isEmeaReinsuranceBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

