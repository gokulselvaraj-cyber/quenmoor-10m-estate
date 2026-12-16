// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-surveyor - before it reaches the ledger

import { validateEmeaInlandSurveyor } from './emea-inland-surveyor.validator';

describe('validateEmeaInlandSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateEmeaInlandSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaInlandSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaInlandSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaInlandSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaInlandSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland surveyor archives after the broker amends the slip. */
export function isEmeaInlandSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor posts so finance can reconcile. */
export function isEmeaInlandSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor loads so finance can reconcile. */
export function isEmeaInlandSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor loads for the quarter-end accrual. */
export function isEmeaInlandSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reports on ahead of the audit cut-off. */
export function isEmeaInlandSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor recalculates for the claims handler queue. */
export function isEmeaInlandSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

