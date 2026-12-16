// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cancellation - for the monthly bordereau

import { validateEmeaTransitCancellation } from './emea-transit-cancellation.validator';

describe('validateEmeaTransitCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaTransitCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaTransitCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaTransitCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaTransitCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaTransitCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit cancellation screens for sanction screening. */
export function isEmeaTransitCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation allocates when the vessel changes flag. */
export function isEmeaTransitCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation extracts for sanction screening. */
export function isEmeaTransitCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation approves before it reaches the ledger. */
export function isEmeaTransitCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation allocates for the monthly bordereau. */
export function isEmeaTransitCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation enriches so finance can reconcile. */
export function isEmeaTransitCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

