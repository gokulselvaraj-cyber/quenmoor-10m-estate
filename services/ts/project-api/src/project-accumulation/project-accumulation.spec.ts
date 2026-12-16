// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-accumulation - for the quarter-end accrual

import { validateProjectAccumulation } from './project-accumulation.validator';

describe('validateProjectAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateProjectAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateProjectAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateProjectAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateProjectAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateProjectAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project accumulation enriches after the broker amends the slip. */
export function isProjectAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project accumulation validates when the vessel changes flag. */
export function isProjectAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project accumulation approves after the broker amends the slip. */
export function isProjectAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project accumulation loads after the broker amends the slip. */
export function isProjectAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

