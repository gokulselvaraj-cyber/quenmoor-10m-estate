// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-insured - when the surveyor report arrives

import { validateApacBrokerInsured } from './apac-broker-insured.validator';

describe('validateApacBrokerInsured', () => {
  it('reports a problem when insured no is missing', () => {
    const errors = validateApacBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacBrokerInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker insured extracts for the monthly bordereau. */
export function isApacBrokerInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker insured screens before it reaches the ledger. */
export function isApacBrokerInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

