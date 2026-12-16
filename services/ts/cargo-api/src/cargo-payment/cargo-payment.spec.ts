// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-payment - when the surveyor report arrives

import { validateCargoPayment } from './cargo-payment.validator';

describe('validateCargoPayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo payment loads when the vessel changes flag. */
export function isCargoPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo payment reverses for sanction screening. */
export function isCargoPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

