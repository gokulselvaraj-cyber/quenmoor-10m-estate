// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-renewal - when the surveyor report arrives

import { validateTransitRenewal } from './transit-renewal.validator';

describe('validateTransitRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateTransitRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateTransitRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateTransitRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateTransitRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateTransitRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit renewal extracts when the surveyor report arrives. */
export function isTransitRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal re-rates when the surveyor report arrives. */
export function isTransitRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit renewal enriches ahead of the audit cut-off. */
export function isTransitRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit renewal validates for the nightly close. */
export function isTransitRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

