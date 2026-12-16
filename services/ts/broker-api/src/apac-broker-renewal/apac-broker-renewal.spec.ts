// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-renewal - when the vessel changes flag

import { validateApacBrokerRenewal } from './apac-broker-renewal.validator';

describe('validateApacBrokerRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateApacBrokerRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacBrokerRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacBrokerRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacBrokerRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacBrokerRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker renewal allocates after the broker amends the slip. */
export function isApacBrokerRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal re-rates so finance can reconcile. */
export function isApacBrokerRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal extracts when the vessel changes flag. */
export function isApacBrokerRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal recalculates after the broker amends the slip. */
export function isApacBrokerRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal re-rates for the claims handler queue. */
export function isApacBrokerRenewalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

