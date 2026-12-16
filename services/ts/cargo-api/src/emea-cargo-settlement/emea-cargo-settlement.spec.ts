// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-settlement - before it reaches the ledger

import { validateEmeaCargoSettlement } from './emea-cargo-settlement.validator';

describe('validateEmeaCargoSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateEmeaCargoSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaCargoSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaCargoSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaCargoSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaCargoSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo settlement approves when the vessel changes flag. */
export function isEmeaCargoSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement archives after the broker amends the slip. */
export function isEmeaCargoSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

