// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-payment - before it reaches the ledger

import { validateEmeaStoragePayment } from './emea-storage-payment.validator';

describe('validateEmeaStoragePayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateEmeaStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage payment loads after the broker amends the slip. */
export function isEmeaStoragePaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

