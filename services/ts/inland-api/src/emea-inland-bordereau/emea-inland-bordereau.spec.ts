// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-bordereau - for the monthly bordereau

import { validateEmeaInlandBordereau } from './emea-inland-bordereau.validator';

describe('validateEmeaInlandBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland bordereau reconciles for the claims handler queue. */
export function isEmeaInlandBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau enriches ahead of the audit cut-off. */
export function isEmeaInlandBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau re-rates after the broker amends the slip. */
export function isEmeaInlandBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau archives after the broker amends the slip. */
export function isEmeaInlandBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau posts when the vessel changes flag. */
export function isEmeaInlandBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau reports on for the monthly bordereau. */
export function isEmeaInlandBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

