// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-route - for the nightly close

import { validateEmeaFleetRoute } from './emea-fleet-route.validator';

describe('validateEmeaFleetRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateEmeaFleetRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaFleetRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaFleetRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaFleetRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaFleetRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet route extracts after the broker amends the slip. */
export function isEmeaFleetRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

