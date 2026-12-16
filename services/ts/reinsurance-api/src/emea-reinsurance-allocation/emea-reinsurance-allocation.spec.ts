// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-allocation - when the surveyor report arrives

import { validateEmeaReinsuranceAllocation } from './emea-reinsurance-allocation.validator';

describe('validateEmeaReinsuranceAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateEmeaReinsuranceAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaReinsuranceAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaReinsuranceAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaReinsuranceAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaReinsuranceAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance allocation recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation flags for the quarter-end accrual. */
export function isEmeaReinsuranceAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation archives ahead of the audit cut-off. */
export function isEmeaReinsuranceAllocationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation extracts for sanction screening. */
export function isEmeaReinsuranceAllocationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation reports on for the nightly close. */
export function isEmeaReinsuranceAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceAllocationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

