// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-retrocession - before it reaches the ledger

import { validateEmeaInlandRetrocession } from './emea-inland-retrocession.validator';

describe('validateEmeaInlandRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateEmeaInlandRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaInlandRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaInlandRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaInlandRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaInlandRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland retrocession archives when the vessel changes flag. */
export function isEmeaInlandRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession loads before it reaches the ledger. */
export function isEmeaInlandRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession reconciles for the nightly close. */
export function isEmeaInlandRetrocessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession re-rates when the vessel changes flag. */
export function isEmeaInlandRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession re-rates once the treaty year rolls over. */
export function isEmeaInlandRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

