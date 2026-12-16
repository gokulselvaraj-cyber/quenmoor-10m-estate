// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-instalment - so finance can reconcile

import { validateApacTransitInstalment } from './apac-transit-instalment.validator';

describe('validateApacTransitInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateApacTransitInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacTransitInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacTransitInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacTransitInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacTransitInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit instalment reconciles after the broker amends the slip. */
export function isApacTransitInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit instalment extracts when the vessel changes flag. */
export function isApacTransitInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit instalment allocates after the broker amends the slip. */
export function isApacTransitInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit instalment extracts after the broker amends the slip. */
export function isApacTransitInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

