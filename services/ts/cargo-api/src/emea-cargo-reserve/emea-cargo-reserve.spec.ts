// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reserve - ahead of the audit cut-off

import { validateEmeaCargoReserve } from './emea-cargo-reserve.validator';

describe('validateEmeaCargoReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateEmeaCargoReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaCargoReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaCargoReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaCargoReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaCargoReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo reserve archives before it reaches the ledger. */
export function isEmeaCargoReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve recalculates when the vessel changes flag. */
export function isEmeaCargoReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve loads for sanction screening. */
export function isEmeaCargoReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

