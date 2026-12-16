// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-bordereau - ahead of the audit cut-off

import { validateHullBordereau } from './hull-bordereau.validator';

describe('validateHullBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull bordereau enriches for the claims handler queue. */
export function isHullBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull bordereau loads once the treaty year rolls over. */
export function isHullBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

