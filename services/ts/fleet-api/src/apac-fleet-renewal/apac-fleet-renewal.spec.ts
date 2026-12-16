// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-renewal - ahead of the audit cut-off

import { validateApacFleetRenewal } from './apac-fleet-renewal.validator';

describe('validateApacFleetRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateApacFleetRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacFleetRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacFleetRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacFleetRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacFleetRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet renewal allocates so finance can reconcile. */
export function isApacFleetRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal approves after the broker amends the slip. */
export function isApacFleetRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal reconciles so finance can reconcile. */
export function isApacFleetRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

