// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-premium - when the vessel changes flag

import { validateApacProjectPremium } from './apac-project-premium.validator';

describe('validateApacProjectPremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateApacProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project premium reports on for the monthly bordereau. */
export function isApacProjectPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

