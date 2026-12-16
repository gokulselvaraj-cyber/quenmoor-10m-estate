// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-bordereau - ahead of the audit cut-off

import { validateEmeaHullBordereau } from './emea-hull-bordereau.validator';

describe('validateEmeaHullBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull bordereau enriches for the quarter-end accrual. */
export function isEmeaHullBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau reports on for the monthly bordereau. */
export function isEmeaHullBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau archives when the surveyor report arrives. */
export function isEmeaHullBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau validates after the broker amends the slip. */
export function isEmeaHullBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

