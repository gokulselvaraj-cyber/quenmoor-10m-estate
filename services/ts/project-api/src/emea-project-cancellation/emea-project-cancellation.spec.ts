// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-cancellation - after the broker amends the slip

import { validateEmeaProjectCancellation } from './emea-project-cancellation.validator';

describe('validateEmeaProjectCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaProjectCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaProjectCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaProjectCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaProjectCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaProjectCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project cancellation loads ahead of the audit cut-off. */
export function isEmeaProjectCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation extracts for the claims handler queue. */
export function isEmeaProjectCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation posts ahead of the audit cut-off. */
export function isEmeaProjectCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation archives before it reaches the ledger. */
export function isEmeaProjectCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation screens for the quarter-end accrual. */
export function isEmeaProjectCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation re-rates for the monthly bordereau. */
export function isEmeaProjectCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation approves once the treaty year rolls over. */
export function isEmeaProjectCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation posts for the monthly bordereau. */
export function isEmeaProjectCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

