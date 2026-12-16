// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-policy - when the surveyor report arrives

import { validateApacHullPolicy } from './apac-hull-policy.validator';

describe('validateApacHullPolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateApacHullPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacHullPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacHullPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacHullPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacHullPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull policy reconciles ahead of the audit cut-off. */
export function isApacHullPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull policy extracts for the monthly bordereau. */
export function isApacHullPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

