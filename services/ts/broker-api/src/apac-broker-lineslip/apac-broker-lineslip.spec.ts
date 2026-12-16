// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-lineslip - when the surveyor report arrives

import { validateApacBrokerLineslip } from './apac-broker-lineslip.validator';

describe('validateApacBrokerLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateApacBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker lineslip extracts after the broker amends the slip. */
export function isApacBrokerLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip extracts for the claims handler queue. */
export function isApacBrokerLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

