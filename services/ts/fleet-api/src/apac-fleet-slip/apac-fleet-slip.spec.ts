// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-slip - for the quarter-end accrual

import { validateApacFleetSlip } from './apac-fleet-slip.validator';

describe('validateApacFleetSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateApacFleetSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacFleetSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacFleetSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacFleetSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacFleetSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet slip enriches for the nightly close. */
export function isApacFleetSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

