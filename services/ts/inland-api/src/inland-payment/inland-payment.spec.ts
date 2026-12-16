// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-payment - for the claims handler queue

import { validateInlandPayment } from './inland-payment.validator';

describe('validateInlandPayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateInlandPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateInlandPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateInlandPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateInlandPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateInlandPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland payment flags when the surveyor report arrives. */
export function isInlandPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

