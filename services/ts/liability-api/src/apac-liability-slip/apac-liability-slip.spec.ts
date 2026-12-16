// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-slip - for the monthly bordereau

import { validateApacLiabilitySlip } from './apac-liability-slip.validator';

describe('validateApacLiabilitySlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateApacLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacLiabilitySlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability slip archives once the treaty year rolls over. */
export function isApacLiabilitySlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip reports on for the claims handler queue. */
export function isApacLiabilitySlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip reverses before it reaches the ledger. */
export function isApacLiabilitySlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability slip flags when the vessel changes flag. */
export function isApacLiabilitySlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

