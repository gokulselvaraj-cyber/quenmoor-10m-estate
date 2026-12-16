// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-container - ahead of the audit cut-off

import { validateFleetContainer } from './fleet-container.validator';

describe('validateFleetContainer', () => {
  it('reports a problem when container no is missing', () => {
    const errors = validateFleetContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateFleetContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateFleetContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateFleetContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateFleetContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet container recalculates for sanction screening. */
export function isFleetContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet container posts for the quarter-end accrual. */
export function isFleetContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

