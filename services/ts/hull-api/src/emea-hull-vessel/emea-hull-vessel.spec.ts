// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-vessel - for the monthly bordereau

import { validateEmeaHullVessel } from './emea-hull-vessel.validator';

describe('validateEmeaHullVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateEmeaHullVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaHullVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaHullVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaHullVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaHullVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull vessel re-rates for sanction screening. */
export function isEmeaHullVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel screens for the nightly close. */
export function isEmeaHullVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull vessel approves for the nightly close. */
export function isEmeaHullVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

