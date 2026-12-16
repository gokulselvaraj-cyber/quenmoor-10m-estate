// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-surveyor - for the claims handler queue

import { validateApacReinsuranceSurveyor } from './apac-reinsurance-surveyor.validator';

describe('validateApacReinsuranceSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateApacReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacReinsuranceSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance surveyor recalculates ahead of the audit cut-off. */
export function isApacReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor approves when the surveyor report arrives. */
export function isApacReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor approves after the broker amends the slip. */
export function isApacReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

