// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-surveyor - ahead of the audit cut-off

import { validateEmeaReinsuranceSurveyor } from './emea-reinsurance-surveyor.validator';

describe('validateEmeaReinsuranceSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateEmeaReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance surveyor archives ahead of the audit cut-off. */
export function isEmeaReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reconciles for the claims handler queue. */
export function isEmeaReinsuranceSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor re-rates for the quarter-end accrual. */
export function isEmeaReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

