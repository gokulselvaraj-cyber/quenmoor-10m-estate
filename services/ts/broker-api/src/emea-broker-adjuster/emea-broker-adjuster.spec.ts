// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-adjuster - for the quarter-end accrual

import { validateEmeaBrokerAdjuster } from './emea-broker-adjuster.validator';

describe('validateEmeaBrokerAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateEmeaBrokerAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaBrokerAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaBrokerAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaBrokerAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaBrokerAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker adjuster re-rates for the nightly close. */
export function isEmeaBrokerAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster archives when the vessel changes flag. */
export function isEmeaBrokerAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster screens for sanction screening. */
export function isEmeaBrokerAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster recalculates before it reaches the ledger. */
export function isEmeaBrokerAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster reconciles for the monthly bordereau. */
export function isEmeaBrokerAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster loads when the vessel changes flag. */
export function isEmeaBrokerAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

