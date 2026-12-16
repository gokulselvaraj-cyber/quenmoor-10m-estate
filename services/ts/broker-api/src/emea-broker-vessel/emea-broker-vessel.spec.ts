// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-vessel - for the monthly bordereau

import { validateEmeaBrokerVessel } from './emea-broker-vessel.validator';

describe('validateEmeaBrokerVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateEmeaBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaBrokerVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker vessel re-rates once the treaty year rolls over. */
export function isEmeaBrokerVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel validates for the nightly close. */
export function isEmeaBrokerVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel reverses after the broker amends the slip. */
export function isEmeaBrokerVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel archives for the nightly close. */
export function isEmeaBrokerVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

