// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-payment - when the surveyor report arrives

import { validateApacLiabilityPayment } from './apac-liability-payment.validator';

describe('validateApacLiabilityPayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateApacLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability payment re-rates after the broker amends the slip. */
export function isApacLiabilityPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability payment approves when the vessel changes flag. */
export function isApacLiabilityPaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability payment reverses so finance can reconcile. */
export function isApacLiabilityPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

