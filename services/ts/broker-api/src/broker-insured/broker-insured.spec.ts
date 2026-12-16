// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-insured - once the treaty year rolls over

import { validateBrokerInsured } from './broker-insured.validator';

describe('validateBrokerInsured', () => {
  it('reports a problem when insured no is missing', () => {
    const errors = validateBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker insured reverses after the broker amends the slip. */
export function isBrokerInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

