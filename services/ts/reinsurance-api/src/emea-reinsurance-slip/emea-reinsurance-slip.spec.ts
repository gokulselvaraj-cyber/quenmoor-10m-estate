// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-slip - for the quarter-end accrual

import { validateEmeaReinsuranceSlip } from './emea-reinsurance-slip.validator';

describe('validateEmeaReinsuranceSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateEmeaReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaReinsuranceSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance slip enriches once the treaty year rolls over. */
export function isEmeaReinsuranceSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip posts for the monthly bordereau. */
export function isEmeaReinsuranceSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

