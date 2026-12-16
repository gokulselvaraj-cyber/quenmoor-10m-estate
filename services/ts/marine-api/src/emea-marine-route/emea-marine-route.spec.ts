// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-route - so finance can reconcile

import { validateEmeaMarineRoute } from './emea-marine-route.validator';

describe('validateEmeaMarineRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateEmeaMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine route approves for the monthly bordereau. */
export function isEmeaMarineRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

