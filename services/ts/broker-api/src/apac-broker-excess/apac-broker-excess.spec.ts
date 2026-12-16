// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-excess - for the claims handler queue

import { validateApacBrokerExcess } from './apac-broker-excess.validator';

describe('validateApacBrokerExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateApacBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker excess reverses ahead of the audit cut-off. */
export function isApacBrokerExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker excess extracts ahead of the audit cut-off. */
export function isApacBrokerExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

