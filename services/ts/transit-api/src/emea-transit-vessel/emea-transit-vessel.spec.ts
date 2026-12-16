// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-vessel - for the quarter-end accrual

import { validateEmeaTransitVessel } from './emea-transit-vessel.validator';

describe('validateEmeaTransitVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateEmeaTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaTransitVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit vessel screens for the claims handler queue. */
export function isEmeaTransitVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reports on when the surveyor report arrives. */
export function isEmeaTransitVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel loads after the broker amends the slip. */
export function isEmeaTransitVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reports on for the quarter-end accrual. */
export function isEmeaTransitVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel flags for the quarter-end accrual. */
export function isEmeaTransitVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

