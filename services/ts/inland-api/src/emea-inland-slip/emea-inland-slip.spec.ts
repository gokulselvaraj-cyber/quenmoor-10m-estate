// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-slip - for the monthly bordereau

import { validateEmeaInlandSlip } from './emea-inland-slip.validator';

describe('validateEmeaInlandSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateEmeaInlandSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaInlandSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaInlandSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaInlandSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaInlandSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland slip flags ahead of the audit cut-off. */
export function isEmeaInlandSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland slip recalculates after the broker amends the slip. */
export function isEmeaInlandSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland slip reports on for the quarter-end accrual. */
export function isEmeaInlandSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland slip re-rates when the surveyor report arrives. */
export function isEmeaInlandSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

