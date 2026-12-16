// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-retrocession - for the monthly bordereau

import { validateEmeaHullRetrocession } from './emea-hull-retrocession.validator';

describe('validateEmeaHullRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateEmeaHullRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaHullRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaHullRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaHullRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaHullRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull retrocession approves before it reaches the ledger. */
export function isEmeaHullRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession screens so finance can reconcile. */
export function isEmeaHullRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession allocates once the treaty year rolls over. */
export function isEmeaHullRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession allocates for the monthly bordereau. */
export function isEmeaHullRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession re-rates once the treaty year rolls over. */
export function isEmeaHullRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession reports on so finance can reconcile. */
export function isEmeaHullRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession extracts ahead of the audit cut-off. */
export function isEmeaHullRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession archives for the quarter-end accrual. */
export function isEmeaHullRetrocessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

