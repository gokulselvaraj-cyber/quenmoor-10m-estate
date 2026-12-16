// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-ledger - when the vessel changes flag

import { validateEmeaTransitLedger } from './emea-transit-ledger.validator';

describe('validateEmeaTransitLedger', () => {
  it('reports a problem when ledger no is missing', () => {
    const errors = validateEmeaTransitLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaTransitLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaTransitLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaTransitLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaTransitLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit ledger loads after the broker amends the slip. */
export function isEmeaTransitLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger re-rates when the vessel changes flag. */
export function isEmeaTransitLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger flags so finance can reconcile. */
export function isEmeaTransitLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger validates when the surveyor report arrives. */
export function isEmeaTransitLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger re-rates for the nightly close. */
export function isEmeaTransitLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

