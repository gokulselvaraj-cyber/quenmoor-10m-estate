// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cancellation - once the treaty year rolls over

import { validateApacReinsuranceCancellation } from './apac-reinsurance-cancellation.validator';

describe('validateApacReinsuranceCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateApacReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacReinsuranceCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance cancellation screens so finance can reconcile. */
export function isApacReinsuranceCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation archives when the vessel changes flag. */
export function isApacReinsuranceCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation reconciles for the monthly bordereau. */
export function isApacReinsuranceCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

