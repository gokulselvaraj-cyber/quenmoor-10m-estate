// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-exposure - once the treaty year rolls over

import { validateApacLiabilityExposure } from './apac-liability-exposure.validator';

describe('validateApacLiabilityExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateApacLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability exposure reverses for the monthly bordereau. */
export function isApacLiabilityExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure reverses when the surveyor report arrives. */
export function isApacLiabilityExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure loads so finance can reconcile. */
export function isApacLiabilityExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure screens for the monthly bordereau. */
export function isApacLiabilityExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure screens for the quarter-end accrual. */
export function isApacLiabilityExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure validates so finance can reconcile. */
export function isApacLiabilityExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure archives when the surveyor report arrives. */
export function isApacLiabilityExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

