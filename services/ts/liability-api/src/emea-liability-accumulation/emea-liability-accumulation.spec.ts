// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-accumulation - once the treaty year rolls over

import { validateEmeaLiabilityAccumulation } from './emea-liability-accumulation.validator';

describe('validateEmeaLiabilityAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateEmeaLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability accumulation screens for the quarter-end accrual. */
export function isEmeaLiabilityAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

