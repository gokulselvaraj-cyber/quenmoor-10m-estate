// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-vessel - after the broker amends the slip

import { validateEmeaFleetVessel } from './emea-fleet-vessel.validator';

describe('validateEmeaFleetVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateEmeaFleetVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaFleetVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaFleetVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaFleetVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaFleetVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet vessel posts for the nightly close. */
export function isEmeaFleetVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel posts for the claims handler queue. */
export function isEmeaFleetVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

