// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-lineslip - for the monthly bordereau

import { validateEmeaInlandLineslip } from './emea-inland-lineslip.validator';

describe('validateEmeaInlandLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaInlandLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaInlandLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaInlandLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaInlandLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaInlandLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland lineslip re-rates so finance can reconcile. */
export function isEmeaInlandLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip posts when the surveyor report arrives. */
export function isEmeaInlandLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip reports on after the broker amends the slip. */
export function isEmeaInlandLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip archives for the quarter-end accrual. */
export function isEmeaInlandLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip reports on after the broker amends the slip. */
export function isEmeaInlandLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip re-rates once the treaty year rolls over. */
export function isEmeaInlandLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

