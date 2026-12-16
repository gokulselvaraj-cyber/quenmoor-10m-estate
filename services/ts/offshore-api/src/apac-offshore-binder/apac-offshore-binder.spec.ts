// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-binder - for the claims handler queue

import { validateApacOffshoreBinder } from './apac-offshore-binder.validator';

describe('validateApacOffshoreBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateApacOffshoreBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacOffshoreBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacOffshoreBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacOffshoreBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacOffshoreBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore binder archives for the monthly bordereau. */
export function isApacOffshoreBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder reverses for the monthly bordereau. */
export function isApacOffshoreBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder recalculates when the surveyor report arrives. */
export function isApacOffshoreBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder flags so finance can reconcile. */
export function isApacOffshoreBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder flags after the broker amends the slip. */
export function isApacOffshoreBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder reports on for the nightly close. */
export function isApacOffshoreBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder posts for sanction screening. */
export function isApacOffshoreBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder extracts for the monthly bordereau. */
export function isApacOffshoreBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder archives before it reaches the ledger. */
export function isApacOffshoreBinderWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

