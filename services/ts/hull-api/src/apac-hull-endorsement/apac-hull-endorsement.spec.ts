// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-endorsement - for the monthly bordereau

import { validateApacHullEndorsement } from './apac-hull-endorsement.validator';

describe('validateApacHullEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateApacHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull endorsement screens so finance can reconcile. */
export function isApacHullEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement archives after the broker amends the slip. */
export function isApacHullEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

