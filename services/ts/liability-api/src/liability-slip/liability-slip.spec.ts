// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-slip - for the monthly bordereau

import { validateLiabilitySlip } from './liability-slip.validator';

describe('validateLiabilitySlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability slip archives ahead of the audit cut-off. */
export function isLiabilitySlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability slip posts for the monthly bordereau. */
export function isLiabilitySlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

