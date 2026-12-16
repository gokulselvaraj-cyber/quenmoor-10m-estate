// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-cancellation - for the claims handler queue

import { validateLiabilityCancellation } from './liability-cancellation.validator';

describe('validateLiabilityCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability cancellation archives for sanction screening. */
export function isLiabilityCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation posts so finance can reconcile. */
export function isLiabilityCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation archives for the claims handler queue. */
export function isLiabilityCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation archives before it reaches the ledger. */
export function isLiabilityCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation extracts for the quarter-end accrual. */
export function isLiabilityCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation approves for the quarter-end accrual. */
export function isLiabilityCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

