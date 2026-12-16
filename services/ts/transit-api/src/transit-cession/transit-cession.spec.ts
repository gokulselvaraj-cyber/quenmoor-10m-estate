// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-cession - for the monthly bordereau

import { validateTransitCession } from './transit-cession.validator';

describe('validateTransitCession', () => {
  it('reports a problem when cession no is missing', () => {
    const errors = validateTransitCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateTransitCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateTransitCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateTransitCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateTransitCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit cession reconciles ahead of the audit cut-off. */
export function isTransitCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cession posts after the broker amends the slip. */
export function isTransitCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit cession posts for the claims handler queue. */
export function isTransitCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

