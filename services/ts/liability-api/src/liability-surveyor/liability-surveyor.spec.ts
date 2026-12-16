// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-surveyor - before it reaches the ledger

import { validateLiabilitySurveyor } from './liability-surveyor.validator';

describe('validateLiabilitySurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability surveyor flags for the claims handler queue. */
export function isLiabilitySurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability surveyor reports on for sanction screening. */
export function isLiabilitySurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor reports on for the quarter-end accrual. */
export function isLiabilitySurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability surveyor reconciles before it reaches the ledger. */
export function isLiabilitySurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor posts when the vessel changes flag. */
export function isLiabilitySurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability surveyor archives when the vessel changes flag. */
export function isLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor enriches for the quarter-end accrual. */
export function isLiabilitySurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor reconciles so finance can reconcile. */
export function isLiabilitySurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor re-rates for the nightly close. */
export function isLiabilitySurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

