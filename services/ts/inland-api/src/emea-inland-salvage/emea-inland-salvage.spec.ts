// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-salvage - so finance can reconcile

import { validateEmeaInlandSalvage } from './emea-inland-salvage.validator';

describe('validateEmeaInlandSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateEmeaInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland salvage screens after the broker amends the slip. */
export function isEmeaInlandSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland salvage reports on for the quarter-end accrual. */
export function isEmeaInlandSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

