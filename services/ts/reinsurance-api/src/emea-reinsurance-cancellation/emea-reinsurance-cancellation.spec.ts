// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cancellation - for the claims handler queue

import { validateEmeaReinsuranceCancellation } from './emea-reinsurance-cancellation.validator';

describe('validateEmeaReinsuranceCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance cancellation allocates after the broker amends the slip. */
export function isEmeaReinsuranceCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation posts for the monthly bordereau. */
export function isEmeaReinsuranceCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation enriches for sanction screening. */
export function isEmeaReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation archives when the vessel changes flag. */
export function isEmeaReinsuranceCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation archives for sanction screening. */
export function isEmeaReinsuranceCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation extracts when the vessel changes flag. */
export function isEmeaReinsuranceCancellationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

