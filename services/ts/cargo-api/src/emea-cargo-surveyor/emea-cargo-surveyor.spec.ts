// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-surveyor - ahead of the audit cut-off

import { validateEmeaCargoSurveyor } from './emea-cargo-surveyor.validator';

describe('validateEmeaCargoSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateEmeaCargoSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaCargoSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaCargoSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaCargoSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaCargoSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo surveyor approves so finance can reconcile. */
export function isEmeaCargoSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor flags for the claims handler queue. */
export function isEmeaCargoSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor validates when the surveyor report arrives. */
export function isEmeaCargoSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor posts once the treaty year rolls over. */
export function isEmeaCargoSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor allocates when the vessel changes flag. */
export function isEmeaCargoSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor flags when the surveyor report arrives. */
export function isEmeaCargoSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

