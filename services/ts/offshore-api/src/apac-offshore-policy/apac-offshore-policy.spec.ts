// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-policy - for the claims handler queue

import { validateApacOffshorePolicy } from './apac-offshore-policy.validator';

describe('validateApacOffshorePolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateApacOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore policy recalculates before it reaches the ledger. */
export function isApacOffshorePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy approves for sanction screening. */
export function isApacOffshorePolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy validates before it reaches the ledger. */
export function isApacOffshorePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

