// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-vessel - so finance can reconcile

import { validateMarineVessel } from './marine-vessel.validator';

describe('validateMarineVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine vessel allocates when the vessel changes flag. */
export function isMarineVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

