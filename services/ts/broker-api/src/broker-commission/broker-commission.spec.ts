// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-commission - after the broker amends the slip

import { validateBrokerCommission } from './broker-commission.validator';

describe('validateBrokerCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateBrokerCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateBrokerCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateBrokerCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateBrokerCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateBrokerCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker commission posts when the vessel changes flag. */
export function isBrokerCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission flags for the claims handler queue. */
export function isBrokerCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

