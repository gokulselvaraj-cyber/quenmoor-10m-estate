// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-binder - for the quarter-end accrual

import { validateApacReinsuranceBinder } from './apac-reinsurance-binder.validator';

describe('validateApacReinsuranceBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateApacReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacReinsuranceBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance binder loads when the vessel changes flag. */
export function isApacReinsuranceBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder recalculates for the nightly close. */
export function isApacReinsuranceBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder approves ahead of the audit cut-off. */
export function isApacReinsuranceBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder reports on before it reaches the ledger. */
export function isApacReinsuranceBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

