// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-surveyor - when the surveyor report arrives

import { validateMarineSurveyor } from './marine-surveyor.validator';

describe('validateMarineSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateMarineSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine surveyor posts after the broker amends the slip. */
export function isMarineSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine surveyor reconciles for the monthly bordereau. */
export function isMarineSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine surveyor reconciles so finance can reconcile. */
export function isMarineSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor reverses when the surveyor report arrives. */
export function isMarineSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine surveyor reports on so finance can reconcile. */
export function isMarineSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor reconciles for the claims handler queue. */
export function isMarineSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor loads when the vessel changes flag. */
export function isMarineSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor posts for the claims handler queue. */
export function isMarineSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor extracts for the quarter-end accrual. */
export function isMarineSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

