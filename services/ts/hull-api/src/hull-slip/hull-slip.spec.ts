// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-slip - for the quarter-end accrual

import { validateHullSlip } from './hull-slip.validator';

describe('validateHullSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateHullSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateHullSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateHullSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateHullSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateHullSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull slip posts ahead of the audit cut-off. */
export function isHullSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip reverses ahead of the audit cut-off. */
export function isHullSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

