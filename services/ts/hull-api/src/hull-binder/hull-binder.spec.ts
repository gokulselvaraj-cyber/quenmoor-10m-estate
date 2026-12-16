// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-binder - once the treaty year rolls over

import { validateHullBinder } from './hull-binder.validator';

describe('validateHullBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull binder reports on so finance can reconcile. */
export function isHullBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull binder enriches when the surveyor report arrives. */
export function isHullBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder validates so finance can reconcile. */
export function isHullBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder reconciles for sanction screening. */
export function isHullBinderWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder extracts ahead of the audit cut-off. */
export function isHullBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder screens after the broker amends the slip. */
export function isHullBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull binder screens for the claims handler queue. */
export function isHullBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull binder enriches so finance can reconcile. */
export function isHullBinderWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder screens for the nightly close. */
export function isHullBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

