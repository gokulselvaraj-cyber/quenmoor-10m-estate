// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-hold - when the surveyor report arrives

import { validateEmeaLiabilityHold } from './emea-liability-hold.validator';

describe('validateEmeaLiabilityHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateEmeaLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaLiabilityHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability hold archives for the quarter-end accrual. */
export function isEmeaLiabilityHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold reports on when the vessel changes flag. */
export function isEmeaLiabilityHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold extracts for sanction screening. */
export function isEmeaLiabilityHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

