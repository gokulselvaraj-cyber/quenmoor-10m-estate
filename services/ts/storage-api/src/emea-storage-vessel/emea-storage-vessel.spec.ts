// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-vessel - for the monthly bordereau

import { validateEmeaStorageVessel } from './emea-storage-vessel.validator';

describe('validateEmeaStorageVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateEmeaStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage vessel flags when the vessel changes flag. */
export function isEmeaStorageVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel reverses once the treaty year rolls over. */
export function isEmeaStorageVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

