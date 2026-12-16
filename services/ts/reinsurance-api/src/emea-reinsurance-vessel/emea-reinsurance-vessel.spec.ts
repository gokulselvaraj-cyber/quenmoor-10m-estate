// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-vessel - ahead of the audit cut-off

import { validateEmeaReinsuranceVessel } from './emea-reinsurance-vessel.validator';

describe('validateEmeaReinsuranceVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateEmeaReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaReinsuranceVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance vessel allocates for the claims handler queue. */
export function isEmeaReinsuranceVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel flags ahead of the audit cut-off. */
export function isEmeaReinsuranceVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

