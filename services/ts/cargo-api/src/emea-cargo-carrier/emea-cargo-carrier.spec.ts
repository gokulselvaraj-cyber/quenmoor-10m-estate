// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-carrier - after the broker amends the slip

import { validateEmeaCargoCarrier } from './emea-cargo-carrier.validator';

describe('validateEmeaCargoCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateEmeaCargoCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaCargoCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaCargoCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaCargoCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaCargoCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo carrier screens before it reaches the ledger. */
export function isEmeaCargoCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier re-rates when the vessel changes flag. */
export function isEmeaCargoCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier recalculates for the quarter-end accrual. */
export function isEmeaCargoCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier allocates so finance can reconcile. */
export function isEmeaCargoCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier validates for sanction screening. */
export function isEmeaCargoCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

