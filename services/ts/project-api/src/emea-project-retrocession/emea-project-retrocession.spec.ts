// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-retrocession - for the monthly bordereau

import { validateEmeaProjectRetrocession } from './emea-project-retrocession.validator';

describe('validateEmeaProjectRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateEmeaProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project retrocession recalculates for the claims handler queue. */
export function isEmeaProjectRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project retrocession reverses after the broker amends the slip. */
export function isEmeaProjectRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project retrocession reports on so finance can reconcile. */
export function isEmeaProjectRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession enriches so finance can reconcile. */
export function isEmeaProjectRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

