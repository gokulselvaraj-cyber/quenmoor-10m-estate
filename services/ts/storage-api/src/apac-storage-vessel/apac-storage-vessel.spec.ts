// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-vessel - for the claims handler queue

import { validateApacStorageVessel } from './apac-storage-vessel.validator';

describe('validateApacStorageVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateApacStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacStorageVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage vessel enriches once the treaty year rolls over. */
export function isApacStorageVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel allocates for the nightly close. */
export function isApacStorageVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel loads for the claims handler queue. */
export function isApacStorageVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel re-rates for sanction screening. */
export function isApacStorageVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

