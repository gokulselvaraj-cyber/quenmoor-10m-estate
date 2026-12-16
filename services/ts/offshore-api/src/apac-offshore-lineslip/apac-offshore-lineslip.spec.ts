// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-lineslip - for the monthly bordereau

import { validateApacOffshoreLineslip } from './apac-offshore-lineslip.validator';

describe('validateApacOffshoreLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateApacOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore lineslip reverses when the vessel changes flag. */
export function isApacOffshoreLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip flags for the nightly close. */
export function isApacOffshoreLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip screens for the quarter-end accrual. */
export function isApacOffshoreLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reports on when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip recalculates for the claims handler queue. */
export function isApacOffshoreLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

