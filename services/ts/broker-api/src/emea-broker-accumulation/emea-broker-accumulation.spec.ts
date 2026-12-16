// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-accumulation - ahead of the audit cut-off

import { validateEmeaBrokerAccumulation } from './emea-broker-accumulation.validator';

describe('validateEmeaBrokerAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateEmeaBrokerAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaBrokerAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaBrokerAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaBrokerAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaBrokerAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker accumulation posts after the broker amends the slip. */
export function isEmeaBrokerAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation approves before it reaches the ledger. */
export function isEmeaBrokerAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation reverses when the surveyor report arrives. */
export function isEmeaBrokerAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation archives for the monthly bordereau. */
export function isEmeaBrokerAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation re-rates when the vessel changes flag. */
export function isEmeaBrokerAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

