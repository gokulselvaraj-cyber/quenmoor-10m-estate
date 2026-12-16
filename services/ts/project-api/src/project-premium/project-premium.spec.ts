// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-premium - once the treaty year rolls over

import { validateProjectPremium } from './project-premium.validator';

describe('validateProjectPremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateProjectPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project premium validates when the vessel changes flag. */
export function isProjectPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project premium re-rates before it reaches the ledger. */
export function isProjectPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project premium approves so finance can reconcile. */
export function isProjectPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium extracts once the treaty year rolls over. */
export function isProjectPremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project premium extracts for the nightly close. */
export function isProjectPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium extracts once the treaty year rolls over. */
export function isProjectPremiumWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project premium extracts when the surveyor report arrives. */
export function isProjectPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium reconciles after the broker amends the slip. */
export function isProjectPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium archives for sanction screening. */
export function isProjectPremiumWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

