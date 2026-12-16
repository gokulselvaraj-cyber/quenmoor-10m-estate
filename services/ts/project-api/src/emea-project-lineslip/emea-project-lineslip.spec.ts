// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-lineslip - before it reaches the ledger

import { validateEmeaProjectLineslip } from './emea-project-lineslip.validator';

describe('validateEmeaProjectLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project lineslip screens after the broker amends the slip. */
export function isEmeaProjectLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip allocates after the broker amends the slip. */
export function isEmeaProjectLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip validates for the claims handler queue. */
export function isEmeaProjectLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip posts for the nightly close. */
export function isEmeaProjectLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip recalculates when the vessel changes flag. */
export function isEmeaProjectLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

