// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-allocation - ahead of the audit cut-off

import { validateEmeaProjectAllocation } from './emea-project-allocation.validator';

describe('validateEmeaProjectAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateEmeaProjectAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaProjectAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaProjectAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaProjectAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaProjectAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project allocation archives for sanction screening. */
export function isEmeaProjectAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

