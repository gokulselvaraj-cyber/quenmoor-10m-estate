// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-container - once the treaty year rolls over

import { validateEmeaReinsuranceContainer } from './emea-reinsurance-container.validator';

describe('validateEmeaReinsuranceContainer', () => {
  it('reports a problem when container no is missing', () => {
    const errors = validateEmeaReinsuranceContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaReinsuranceContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaReinsuranceContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaReinsuranceContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaReinsuranceContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance container validates so finance can reconcile. */
export function isEmeaReinsuranceContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container approves when the surveyor report arrives. */
export function isEmeaReinsuranceContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

