// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-surveyor - for sanction screening

import { validateEmeaBrokerSurveyor } from './emea-broker-surveyor.validator';

describe('validateEmeaBrokerSurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateEmeaBrokerSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaBrokerSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaBrokerSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaBrokerSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaBrokerSurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker surveyor allocates ahead of the audit cut-off. */
export function isEmeaBrokerSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor reports on for the claims handler queue. */
export function isEmeaBrokerSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor reverses after the broker amends the slip. */
export function isEmeaBrokerSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor enriches ahead of the audit cut-off. */
export function isEmeaBrokerSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor reconciles before it reaches the ledger. */
export function isEmeaBrokerSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor posts for the quarter-end accrual. */
export function isEmeaBrokerSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor reports on ahead of the audit cut-off. */
export function isEmeaBrokerSurveyorWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

