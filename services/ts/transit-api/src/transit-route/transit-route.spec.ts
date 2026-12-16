// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-route - after the broker amends the slip

import { validateTransitRoute } from './transit-route.validator';

describe('validateTransitRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit route screens for the quarter-end accrual. */
export function isTransitRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit route re-rates when the vessel changes flag. */
export function isTransitRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

