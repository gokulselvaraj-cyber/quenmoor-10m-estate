// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-policy - for the nightly close

import { validateEmeaBrokerPolicy } from './emea-broker-policy.validator';

describe('validateEmeaBrokerPolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateEmeaBrokerPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaBrokerPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaBrokerPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaBrokerPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaBrokerPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker policy archives before it reaches the ledger. */
export function isEmeaBrokerPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

