// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-vessel - for the claims handler queue

import { validateApacBrokerVessel } from './apac-broker-vessel.validator';

describe('validateApacBrokerVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateApacBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker vessel re-rates for the claims handler queue. */
export function isApacBrokerVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel enriches after the broker amends the slip. */
export function isApacBrokerVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel allocates before it reaches the ledger. */
export function isApacBrokerVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel recalculates when the vessel changes flag. */
export function isApacBrokerVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

