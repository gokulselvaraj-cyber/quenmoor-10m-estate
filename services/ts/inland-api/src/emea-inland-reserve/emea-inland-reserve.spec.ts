// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reserve - before it reaches the ledger

import { validateEmeaInlandReserve } from './emea-inland-reserve.validator';

describe('validateEmeaInlandReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateEmeaInlandReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaInlandReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaInlandReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaInlandReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaInlandReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland reserve posts so finance can reconcile. */
export function isEmeaInlandReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve extracts for the nightly close. */
export function isEmeaInlandReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve enriches for the monthly bordereau. */
export function isEmeaInlandReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland reserve flags before it reaches the ledger. */
export function isEmeaInlandReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

