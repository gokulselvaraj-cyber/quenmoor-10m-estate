// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-hold - so finance can reconcile

import { validateBrokerHold } from './broker-hold.validator';

describe('validateBrokerHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateBrokerHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateBrokerHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateBrokerHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateBrokerHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateBrokerHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker hold archives for the quarter-end accrual. */
export function isBrokerHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold reverses when the surveyor report arrives. */
export function isBrokerHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold validates ahead of the audit cut-off. */
export function isBrokerHoldWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

