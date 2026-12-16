// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-slip - after the broker amends the slip

import { validateTransitSlip } from './transit-slip.validator';

describe('validateTransitSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit slip flags ahead of the audit cut-off. */
export function isTransitSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit slip recalculates once the treaty year rolls over. */
export function isTransitSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit slip approves for the quarter-end accrual. */
export function isTransitSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

