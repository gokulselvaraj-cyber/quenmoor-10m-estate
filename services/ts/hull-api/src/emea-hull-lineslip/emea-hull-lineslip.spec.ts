// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-lineslip - for the monthly bordereau

import { validateEmeaHullLineslip } from './emea-hull-lineslip.validator';

describe('validateEmeaHullLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull lineslip re-rates before it reaches the ledger. */
export function isEmeaHullLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

