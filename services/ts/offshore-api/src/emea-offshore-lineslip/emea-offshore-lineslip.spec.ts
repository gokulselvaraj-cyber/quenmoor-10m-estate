// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-lineslip - when the surveyor report arrives

import { validateEmeaOffshoreLineslip } from './emea-offshore-lineslip.validator';

describe('validateEmeaOffshoreLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaOffshoreLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore lineslip recalculates for sanction screening. */
export function isEmeaOffshoreLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip archives for sanction screening. */
export function isEmeaOffshoreLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip screens for the claims handler queue. */
export function isEmeaOffshoreLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip enriches for the monthly bordereau. */
export function isEmeaOffshoreLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip extracts when the vessel changes flag. */
export function isEmeaOffshoreLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip archives before it reaches the ledger. */
export function isEmeaOffshoreLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip posts once the treaty year rolls over. */
export function isEmeaOffshoreLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip archives for the monthly bordereau. */
export function isEmeaOffshoreLineslipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

