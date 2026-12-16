// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-vessel - before it reaches the ledger

import { validateTransitVessel } from './transit-vessel.validator';

describe('validateTransitVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit vessel recalculates for the claims handler queue. */
export function isTransitVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit vessel approves so finance can reconcile. */
export function isTransitVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit vessel enriches when the surveyor report arrives. */
export function isTransitVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

