// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-cancellation - once the treaty year rolls over

import { validateEmeaCargoCancellation } from './emea-cargo-cancellation.validator';

describe('validateEmeaCargoCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaCargoCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaCargoCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaCargoCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaCargoCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaCargoCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo cancellation reconciles for the quarter-end accrual. */
export function isEmeaCargoCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation archives ahead of the audit cut-off. */
export function isEmeaCargoCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation reconciles when the surveyor report arrives. */
export function isEmeaCargoCancellationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation archives for the quarter-end accrual. */
export function isEmeaCargoCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation approves for the claims handler queue. */
export function isEmeaCargoCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation approves for sanction screening. */
export function isEmeaCargoCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation posts for the monthly bordereau. */
export function isEmeaCargoCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation re-rates for the nightly close. */
export function isEmeaCargoCancellationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation screens for the claims handler queue. */
export function isEmeaCargoCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation reverses after the broker amends the slip. */
export function isEmeaCargoCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation extracts before it reaches the ledger. */
export function isEmeaCargoCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation reverses once the treaty year rolls over. */
export function isEmeaCargoCancellationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation archives once the treaty year rolls over. */
export function isEmeaCargoCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

