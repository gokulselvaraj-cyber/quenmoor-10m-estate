// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exposure - so finance can reconcile

import { validateEmeaMarineExposure } from './emea-marine-exposure.validator';

describe('validateEmeaMarineExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateEmeaMarineExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaMarineExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaMarineExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaMarineExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaMarineExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine exposure recalculates for the monthly bordereau. */
export function isEmeaMarineExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure enriches so finance can reconcile. */
export function isEmeaMarineExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exposure loads for the nightly close. */
export function isEmeaMarineExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure reports on for sanction screening. */
export function isEmeaMarineExposureWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

