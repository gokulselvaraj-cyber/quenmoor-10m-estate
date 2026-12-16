// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-allocation - once the treaty year rolls over

import { validateApacBrokerAllocation } from './apac-broker-allocation.validator';

describe('validateApacBrokerAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateApacBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker allocation enriches before it reaches the ledger. */
export function isApacBrokerAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation reverses after the broker amends the slip. */
export function isApacBrokerAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation reports on so finance can reconcile. */
export function isApacBrokerAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation flags for the claims handler queue. */
export function isApacBrokerAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation re-rates when the surveyor report arrives. */
export function isApacBrokerAllocationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation posts for the monthly bordereau. */
export function isApacBrokerAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

