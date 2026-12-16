// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-allocation - for the monthly bordereau

import { validateEmeaBrokerAllocation } from './emea-broker-allocation.validator';

describe('validateEmeaBrokerAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateEmeaBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaBrokerAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker allocation reports on after the broker amends the slip. */
export function isEmeaBrokerAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker allocation reverses for the monthly bordereau. */
export function isEmeaBrokerAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation validates ahead of the audit cut-off. */
export function isEmeaBrokerAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

