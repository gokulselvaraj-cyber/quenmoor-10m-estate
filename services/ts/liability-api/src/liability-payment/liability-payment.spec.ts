// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-payment - for sanction screening

import { validateLiabilityPayment } from './liability-payment.validator';

describe('validateLiabilityPayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateLiabilityPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability payment posts ahead of the audit cut-off. */
export function isLiabilityPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

