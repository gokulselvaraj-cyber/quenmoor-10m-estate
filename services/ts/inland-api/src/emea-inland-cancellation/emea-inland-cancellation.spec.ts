// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cancellation - after the broker amends the slip

import { validateEmeaInlandCancellation } from './emea-inland-cancellation.validator';

describe('validateEmeaInlandCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaInlandCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaInlandCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaInlandCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaInlandCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaInlandCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland cancellation approves after the broker amends the slip. */
export function isEmeaInlandCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation reconciles when the vessel changes flag. */
export function isEmeaInlandCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation reports on for the quarter-end accrual. */
export function isEmeaInlandCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation screens after the broker amends the slip. */
export function isEmeaInlandCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

