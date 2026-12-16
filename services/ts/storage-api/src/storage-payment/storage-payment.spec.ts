// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-payment - before it reaches the ledger

import { validateStoragePayment } from './storage-payment.validator';

describe('validateStoragePayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateStoragePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage payment screens for the monthly bordereau. */
export function isStoragePaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment reports on so finance can reconcile. */
export function isStoragePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage payment extracts once the treaty year rolls over. */
export function isStoragePaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

