// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-reconciliation - for the monthly bordereau

import { validateEmeaMarineReconciliation } from './emea-marine-reconciliation.validator';

describe('validateEmeaMarineReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine reconciliation recalculates ahead of the audit cut-off. */
export function isEmeaMarineReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation enriches once the treaty year rolls over. */
export function isEmeaMarineReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation enriches when the surveyor report arrives. */
export function isEmeaMarineReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation flags ahead of the audit cut-off. */
export function isEmeaMarineReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation reports on once the treaty year rolls over. */
export function isEmeaMarineReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation flags once the treaty year rolls over. */
export function isEmeaMarineReconciliationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation archives when the vessel changes flag. */
export function isEmeaMarineReconciliationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

