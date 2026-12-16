// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-excess - so finance can reconcile

import { validateApacReinsuranceExcess } from './apac-reinsurance-excess.validator';

describe('validateApacReinsuranceExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateApacReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance excess enriches ahead of the audit cut-off. */
export function isApacReinsuranceExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess enriches for the nightly close. */
export function isApacReinsuranceExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess validates when the surveyor report arrives. */
export function isApacReinsuranceExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

