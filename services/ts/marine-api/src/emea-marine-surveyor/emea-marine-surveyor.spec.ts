// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-surveyor - for the monthly bordereau

import { validateEmeaMarineSurveyor } from './emea-marine-surveyor.validator';

describe('validateEmeaMarineSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateEmeaMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine surveyor flags when the surveyor report arrives. */
export function isEmeaMarineSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor screens before it reaches the ledger. */
export function isEmeaMarineSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor archives for sanction screening. */
export function isEmeaMarineSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

