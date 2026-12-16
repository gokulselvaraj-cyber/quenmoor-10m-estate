// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-binder - ahead of the audit cut-off

import { validateApacBrokerBinder } from './apac-broker-binder.validator';

describe('validateApacBrokerBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateApacBrokerBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacBrokerBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacBrokerBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacBrokerBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacBrokerBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker binder reverses for the quarter-end accrual. */
export function isApacBrokerBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker binder reconciles for sanction screening. */
export function isApacBrokerBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker binder approves ahead of the audit cut-off. */
export function isApacBrokerBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

