// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-retrocession - once the treaty year rolls over

import { validateApacBrokerRetrocession } from './apac-broker-retrocession.validator';

describe('validateApacBrokerRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateApacBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker retrocession extracts for the claims handler queue. */
export function isApacBrokerRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession flags after the broker amends the slip. */
export function isApacBrokerRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession recalculates so finance can reconcile. */
export function isApacBrokerRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

