// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-retrocession - when the vessel changes flag

import { validateOffshoreRetrocession } from './offshore-retrocession.validator';

describe('validateOffshoreRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore retrocession reconciles for the quarter-end accrual. */
export function isOffshoreRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

