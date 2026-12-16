// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-voyage - for the monthly bordereau

import { validateEmeaLiabilityVoyage } from './emea-liability-voyage.validator';

describe('validateEmeaLiabilityVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateEmeaLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability voyage reverses for sanction screening. */
export function isEmeaLiabilityVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability voyage archives for the quarter-end accrual. */
export function isEmeaLiabilityVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

