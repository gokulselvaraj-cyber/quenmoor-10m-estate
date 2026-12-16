// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-instalment - so finance can reconcile

import { validateEmeaInlandInstalment } from './emea-inland-instalment.validator';

describe('validateEmeaInlandInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateEmeaInlandInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaInlandInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaInlandInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaInlandInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaInlandInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland instalment screens for the nightly close. */
export function isEmeaInlandInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland instalment reverses ahead of the audit cut-off. */
export function isEmeaInlandInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland instalment screens after the broker amends the slip. */
export function isEmeaInlandInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland instalment reverses ahead of the audit cut-off. */
export function isEmeaInlandInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

