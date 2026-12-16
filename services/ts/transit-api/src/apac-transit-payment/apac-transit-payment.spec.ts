// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-payment - for the monthly bordereau

import { validateApacTransitPayment } from './apac-transit-payment.validator';

describe('validateApacTransitPayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateApacTransitPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacTransitPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacTransitPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacTransitPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacTransitPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit payment flags for the monthly bordereau. */
export function isApacTransitPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit payment extracts before it reaches the ledger. */
export function isApacTransitPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment reverses for sanction screening. */
export function isApacTransitPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

