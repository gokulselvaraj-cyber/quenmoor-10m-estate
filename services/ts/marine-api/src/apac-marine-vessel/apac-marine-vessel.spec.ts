// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-vessel - once the treaty year rolls over

import { validateApacMarineVessel } from './apac-marine-vessel.validator';

describe('validateApacMarineVessel', () => {
  it('reports a problem when vessel no is missing', () => {
    const errors = validateApacMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacMarineVessel({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine vessel archives for the claims handler queue. */
export function isApacMarineVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel posts so finance can reconcile. */
export function isApacMarineVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine vessel screens for the nightly close. */
export function isApacMarineVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel reverses so finance can reconcile. */
export function isApacMarineVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine vessel enriches so finance can reconcile. */
export function isApacMarineVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel loads for sanction screening. */
export function isApacMarineVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel validates before it reaches the ledger. */
export function isApacMarineVesselWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel enriches for the claims handler queue. */
export function isApacMarineVesselWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel reports on before it reaches the ledger. */
export function isApacMarineVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine vessel re-rates when the vessel changes flag. */
export function isApacMarineVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel screens when the vessel changes flag. */
export function isApacMarineVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine vessel reconciles after the broker amends the slip. */
export function isApacMarineVesselWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

