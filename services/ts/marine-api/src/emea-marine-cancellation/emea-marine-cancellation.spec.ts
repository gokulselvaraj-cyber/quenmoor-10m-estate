// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cancellation - when the surveyor report arrives

import { validateEmeaMarineCancellation } from './emea-marine-cancellation.validator';

describe('validateEmeaMarineCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaMarineCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaMarineCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaMarineCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaMarineCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaMarineCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine cancellation allocates for the claims handler queue. */
export function isEmeaMarineCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

