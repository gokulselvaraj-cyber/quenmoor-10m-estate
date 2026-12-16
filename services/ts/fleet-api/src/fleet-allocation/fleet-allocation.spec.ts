// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-allocation - when the surveyor report arrives

import { validateFleetAllocation } from './fleet-allocation.validator';

describe('validateFleetAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateFleetAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet allocation approves for the monthly bordereau. */
export function isFleetAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet allocation archives when the surveyor report arrives. */
export function isFleetAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

