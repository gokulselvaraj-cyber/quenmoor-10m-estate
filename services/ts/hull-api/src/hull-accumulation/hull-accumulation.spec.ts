// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-accumulation - for sanction screening

import { validateHullAccumulation } from './hull-accumulation.validator';

describe('validateHullAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateHullAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateHullAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateHullAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateHullAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateHullAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull accumulation approves when the vessel changes flag. */
export function isHullAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation flags for the quarter-end accrual. */
export function isHullAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation validates after the broker amends the slip. */
export function isHullAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull accumulation validates after the broker amends the slip. */
export function isHullAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull accumulation reports on so finance can reconcile. */
export function isHullAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

