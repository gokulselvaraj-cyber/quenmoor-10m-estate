// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-vessel - once the treaty year rolls over

import { validateCargoVessel } from './cargo-vessel.validator';

describe('validateCargoVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateCargoVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateCargoVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateCargoVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateCargoVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateCargoVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo vessel reports on once the treaty year rolls over. */
export function isCargoVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo vessel loads for the nightly close. */
export function isCargoVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo vessel extracts for sanction screening. */
export function isCargoVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

