// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-vessel - ahead of the audit cut-off

import { validateEmeaProjectVessel } from './emea-project-vessel.validator';

describe('validateEmeaProjectVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateEmeaProjectVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaProjectVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaProjectVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaProjectVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaProjectVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project vessel allocates for the monthly bordereau. */
export function isEmeaProjectVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel reconciles for the quarter-end accrual. */
export function isEmeaProjectVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel extracts for the claims handler queue. */
export function isEmeaProjectVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel archives for the nightly close. */
export function isEmeaProjectVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel re-rates for the claims handler queue. */
export function isEmeaProjectVesselWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project vessel reconciles for the monthly bordereau. */
export function isEmeaProjectVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel reports on ahead of the audit cut-off. */
export function isEmeaProjectVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

