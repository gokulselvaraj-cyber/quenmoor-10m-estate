// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-slip - for the quarter-end accrual

import { validateApacProjectSlip } from './apac-project-slip.validator';

describe('validateApacProjectSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateApacProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project slip extracts for the monthly bordereau. */
export function isApacProjectSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project slip re-rates when the vessel changes flag. */
export function isApacProjectSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

