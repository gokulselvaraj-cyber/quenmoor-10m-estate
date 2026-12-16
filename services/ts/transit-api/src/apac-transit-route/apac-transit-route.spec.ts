// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-route - for the claims handler queue

import { validateApacTransitRoute } from './apac-transit-route.validator';

describe('validateApacTransitRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateApacTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacTransitRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit route allocates when the vessel changes flag. */
export function isApacTransitRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit route screens ahead of the audit cut-off. */
export function isApacTransitRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit route allocates before it reaches the ledger. */
export function isApacTransitRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

