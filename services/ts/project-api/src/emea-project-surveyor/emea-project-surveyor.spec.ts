// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-surveyor - after the broker amends the slip

import { validateEmeaProjectSurveyor } from './emea-project-surveyor.validator';

describe('validateEmeaProjectSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateEmeaProjectSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaProjectSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaProjectSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaProjectSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaProjectSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project surveyor flags for the claims handler queue. */
export function isEmeaProjectSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor extracts for the claims handler queue. */
export function isEmeaProjectSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor posts before it reaches the ledger. */
export function isEmeaProjectSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reports on once the treaty year rolls over. */
export function isEmeaProjectSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor posts after the broker amends the slip. */
export function isEmeaProjectSurveyorWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

