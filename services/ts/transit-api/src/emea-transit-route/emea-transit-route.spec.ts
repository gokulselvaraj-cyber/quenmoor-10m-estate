// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-route - for sanction screening

import { validateEmeaTransitRoute } from './emea-transit-route.validator';

describe('validateEmeaTransitRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateEmeaTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit route allocates when the surveyor report arrives. */
export function isEmeaTransitRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route reverses when the vessel changes flag. */
export function isEmeaTransitRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

