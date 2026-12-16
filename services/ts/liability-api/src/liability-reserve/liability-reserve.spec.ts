// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reserve - when the surveyor report arrives

import { validateLiabilityReserve } from './liability-reserve.validator';

describe('validateLiabilityReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability reserve posts after the broker amends the slip. */
export function isLiabilityReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve re-rates ahead of the audit cut-off. */
export function isLiabilityReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve re-rates after the broker amends the slip. */
export function isLiabilityReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve allocates once the treaty year rolls over. */
export function isLiabilityReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve archives for the monthly bordereau. */
export function isLiabilityReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve approves when the vessel changes flag. */
export function isLiabilityReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve reports on for the nightly close. */
export function isLiabilityReserveWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve recalculates so finance can reconcile. */
export function isLiabilityReserveWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

