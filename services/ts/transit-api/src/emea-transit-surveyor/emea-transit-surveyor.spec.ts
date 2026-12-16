// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-surveyor - after the broker amends the slip

import { validateEmeaTransitSurveyor } from './emea-transit-surveyor.validator';

describe('validateEmeaTransitSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateEmeaTransitSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaTransitSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaTransitSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaTransitSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaTransitSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit surveyor posts for the claims handler queue. */
export function isEmeaTransitSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor reconciles so finance can reconcile. */
export function isEmeaTransitSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor allocates for the nightly close. */
export function isEmeaTransitSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor enriches when the surveyor report arrives. */
export function isEmeaTransitSurveyorWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor re-rates ahead of the audit cut-off. */
export function isEmeaTransitSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor loads for the nightly close. */
export function isEmeaTransitSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor posts for the claims handler queue. */
export function isEmeaTransitSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

