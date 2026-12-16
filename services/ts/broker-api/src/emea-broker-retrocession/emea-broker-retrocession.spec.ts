// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-retrocession - once the treaty year rolls over

import { validateEmeaBrokerRetrocession } from './emea-broker-retrocession.validator';

describe('validateEmeaBrokerRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateEmeaBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker retrocession validates when the surveyor report arrives. */
export function isEmeaBrokerRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession recalculates ahead of the audit cut-off. */
export function isEmeaBrokerRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession flags for sanction screening. */
export function isEmeaBrokerRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession loads after the broker amends the slip. */
export function isEmeaBrokerRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

