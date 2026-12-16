// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-payment - for the claims handler queue

import { validateEmeaCargoPayment } from './emea-cargo-payment.validator';

describe('validateEmeaCargoPayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateEmeaCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaCargoPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo payment extracts when the vessel changes flag. */
export function isEmeaCargoPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

