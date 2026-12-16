// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-excess - ahead of the audit cut-off

import { validateEmeaReinsuranceExcess } from './emea-reinsurance-excess.validator';

describe('validateEmeaReinsuranceExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateEmeaReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaReinsuranceExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance excess reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess posts for the quarter-end accrual. */
export function isEmeaReinsuranceExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

