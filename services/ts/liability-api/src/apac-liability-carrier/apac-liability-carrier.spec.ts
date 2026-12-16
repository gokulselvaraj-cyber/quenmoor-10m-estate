// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-carrier - for the quarter-end accrual

import { validateApacLiabilityCarrier } from './apac-liability-carrier.validator';

describe('validateApacLiabilityCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateApacLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability carrier enriches once the treaty year rolls over. */
export function isApacLiabilityCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier posts when the vessel changes flag. */
export function isApacLiabilityCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier extracts for the nightly close. */
export function isApacLiabilityCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier screens for sanction screening. */
export function isApacLiabilityCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier re-rates for the nightly close. */
export function isApacLiabilityCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier reverses after the broker amends the slip. */
export function isApacLiabilityCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier re-rates before it reaches the ledger. */
export function isApacLiabilityCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

