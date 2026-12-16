// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-lineslip - before it reaches the ledger

import { validateApacHullLineslip } from './apac-hull-lineslip.validator';

describe('validateApacHullLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateApacHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacHullLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull lineslip enriches once the treaty year rolls over. */
export function isApacHullLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip posts before it reaches the ledger. */
export function isApacHullLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip validates for the nightly close. */
export function isApacHullLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

