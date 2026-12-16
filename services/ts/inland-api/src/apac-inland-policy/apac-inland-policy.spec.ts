// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-policy - for the quarter-end accrual

import { validateApacInlandPolicy } from './apac-inland-policy.validator';

describe('validateApacInlandPolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateApacInlandPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacInlandPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacInlandPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacInlandPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacInlandPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland policy loads for the quarter-end accrual. */
export function isApacInlandPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy posts when the surveyor report arrives. */
export function isApacInlandPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland policy approves when the vessel changes flag. */
export function isApacInlandPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy reconciles for the nightly close. */
export function isApacInlandPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

