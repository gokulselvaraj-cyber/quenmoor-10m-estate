// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-payment - when the vessel changes flag

import { validateEmeaMarinePayment } from './emea-marine-payment.validator';

describe('validateEmeaMarinePayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateEmeaMarinePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarinePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaMarinePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaMarinePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaMarinePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaMarinePayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine payment flags before it reaches the ledger. */
export function isEmeaMarinePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine payment posts when the vessel changes flag. */
export function isEmeaMarinePaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine payment enriches for the claims handler queue. */
export function isEmeaMarinePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment extracts after the broker amends the slip. */
export function isEmeaMarinePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment flags after the broker amends the slip. */
export function isEmeaMarinePaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment flags for sanction screening. */
export function isEmeaMarinePaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment flags so finance can reconcile. */
export function isEmeaMarinePaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine payment loads before it reaches the ledger. */
export function isEmeaMarinePaymentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine payment posts for sanction screening. */
export function isEmeaMarinePaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

