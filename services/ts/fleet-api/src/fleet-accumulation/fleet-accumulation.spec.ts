// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-accumulation - before it reaches the ledger

import { validateFleetAccumulation } from './fleet-accumulation.validator';

describe('validateFleetAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateFleetAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateFleetAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateFleetAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateFleetAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateFleetAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet accumulation re-rates for the monthly bordereau. */
export function isFleetAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet accumulation allocates for the quarter-end accrual. */
export function isFleetAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet accumulation allocates after the broker amends the slip. */
export function isFleetAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

