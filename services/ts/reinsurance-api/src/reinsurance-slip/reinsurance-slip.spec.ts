// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-slip - when the surveyor report arrives

import { validateReinsuranceSlip } from './reinsurance-slip.validator';

describe('validateReinsuranceSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance slip screens for the monthly bordereau. */
export function isReinsuranceSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance slip screens for the quarter-end accrual. */
export function isReinsuranceSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

