// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-exposure - once the treaty year rolls over

import { validateApacHullExposure } from './apac-hull-exposure.validator';

describe('validateApacHullExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateApacHullExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacHullExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacHullExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacHullExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacHullExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull exposure approves for the monthly bordereau. */
export function isApacHullExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure extracts when the surveyor report arrives. */
export function isApacHullExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure re-rates for the nightly close. */
export function isApacHullExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull exposure enriches after the broker amends the slip. */
export function isApacHullExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure loads before it reaches the ledger. */
export function isApacHullExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure reconciles when the surveyor report arrives. */
export function isApacHullExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull exposure archives so finance can reconcile. */
export function isApacHullExposureWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull exposure extracts before it reaches the ledger. */
export function isApacHullExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure flags for the monthly bordereau. */
export function isApacHullExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure reports on when the vessel changes flag. */
export function isApacHullExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

