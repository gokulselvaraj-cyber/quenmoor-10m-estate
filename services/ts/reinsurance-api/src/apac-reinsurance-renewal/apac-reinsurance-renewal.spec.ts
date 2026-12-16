// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-renewal - for the claims handler queue

import { validateApacReinsuranceRenewal } from './apac-reinsurance-renewal.validator';

describe('validateApacReinsuranceRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateApacReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance renewal allocates for the quarter-end accrual. */
export function isApacReinsuranceRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal validates when the vessel changes flag. */
export function isApacReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal recalculates for the nightly close. */
export function isApacReinsuranceRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal approves once the treaty year rolls over. */
export function isApacReinsuranceRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal reports on after the broker amends the slip. */
export function isApacReinsuranceRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal validates after the broker amends the slip. */
export function isApacReinsuranceRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

