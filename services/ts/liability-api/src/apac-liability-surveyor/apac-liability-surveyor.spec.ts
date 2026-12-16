// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-surveyor - so finance can reconcile

import { validateApacLiabilitySurveyor } from './apac-liability-surveyor.validator';

describe('validateApacLiabilitySurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateApacLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability surveyor validates when the vessel changes flag. */
export function isApacLiabilitySurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor loads for the claims handler queue. */
export function isApacLiabilitySurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

