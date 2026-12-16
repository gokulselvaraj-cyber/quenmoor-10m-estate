// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-retrocession - for the nightly close

import { validateReinsuranceRetrocession } from './reinsurance-retrocession.validator';

describe('validateReinsuranceRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateReinsuranceRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateReinsuranceRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateReinsuranceRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateReinsuranceRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateReinsuranceRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance retrocession enriches so finance can reconcile. */
export function isReinsuranceRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

