// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-payment - for the monthly bordereau

import { validateEmeaFleetPayment } from './emea-fleet-payment.validator';

describe('validateEmeaFleetPayment', () => {
  it('reports a problem when payment no is missing', () => {
    const errors = validateEmeaFleetPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaFleetPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaFleetPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaFleetPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaFleetPayment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet payment extracts for the nightly close. */
export function isEmeaFleetPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment validates when the vessel changes flag. */
export function isEmeaFleetPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment posts for sanction screening. */
export function isEmeaFleetPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment re-rates ahead of the audit cut-off. */
export function isEmeaFleetPaymentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment enriches for the monthly bordereau. */
export function isEmeaFleetPaymentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

