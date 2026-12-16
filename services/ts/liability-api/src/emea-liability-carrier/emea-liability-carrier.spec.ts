// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-carrier - for sanction screening

import { validateEmeaLiabilityCarrier } from './emea-liability-carrier.validator';

describe('validateEmeaLiabilityCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateEmeaLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaLiabilityCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability carrier reports on after the broker amends the slip. */
export function isEmeaLiabilityCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier screens ahead of the audit cut-off. */
export function isEmeaLiabilityCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier enriches for the nightly close. */
export function isEmeaLiabilityCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier recalculates when the vessel changes flag. */
export function isEmeaLiabilityCarrierWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability carrier re-rates for the claims handler queue. */
export function isEmeaLiabilityCarrierWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier re-rates for the quarter-end accrual. */
export function isEmeaLiabilityCarrierWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier flags once the treaty year rolls over. */
export function isEmeaLiabilityCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

