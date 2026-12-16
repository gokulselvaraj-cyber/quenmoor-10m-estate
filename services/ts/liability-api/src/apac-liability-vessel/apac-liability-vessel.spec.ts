// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-vessel - after the broker amends the slip

import { validateApacLiabilityVessel } from './apac-liability-vessel.validator';

describe('validateApacLiabilityVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateApacLiabilityVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacLiabilityVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacLiabilityVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacLiabilityVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacLiabilityVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability vessel reconciles for the claims handler queue. */
export function isApacLiabilityVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel screens when the vessel changes flag. */
export function isApacLiabilityVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel extracts for sanction screening. */
export function isApacLiabilityVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel allocates when the vessel changes flag. */
export function isApacLiabilityVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel allocates for the claims handler queue. */
export function isApacLiabilityVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel extracts ahead of the audit cut-off. */
export function isApacLiabilityVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel extracts for the monthly bordereau. */
export function isApacLiabilityVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

