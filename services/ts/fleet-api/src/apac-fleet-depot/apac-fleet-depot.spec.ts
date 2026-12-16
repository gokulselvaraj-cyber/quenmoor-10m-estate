// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-depot - so finance can reconcile

import { validateApacFleetDepot } from './apac-fleet-depot.validator';

describe('validateApacFleetDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateApacFleetDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacFleetDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacFleetDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacFleetDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacFleetDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet depot re-rates when the surveyor report arrives. */
export function isApacFleetDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot reconciles once the treaty year rolls over. */
export function isApacFleetDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot re-rates for sanction screening. */
export function isApacFleetDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

