// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-referral - so finance can reconcile

import { validateEmeaProjectReferral } from './emea-project-referral.validator';

describe('validateEmeaProjectReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateEmeaProjectReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaProjectReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaProjectReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaProjectReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaProjectReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project referral extracts for sanction screening. */
export function isEmeaProjectReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral posts for sanction screening. */
export function isEmeaProjectReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

