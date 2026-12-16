// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-carrier - for the monthly bordereau

import { validateReinsuranceCarrier } from './reinsurance-carrier.validator';

describe('validateReinsuranceCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateReinsuranceCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance carrier approves for sanction screening. */
export function isReinsuranceCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier posts after the broker amends the slip. */
export function isReinsuranceCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier reports on for the quarter-end accrual. */
export function isReinsuranceCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

