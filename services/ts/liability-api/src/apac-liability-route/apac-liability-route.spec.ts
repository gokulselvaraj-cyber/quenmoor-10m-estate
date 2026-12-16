// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-route - when the surveyor report arrives

import { validateApacLiabilityRoute } from './apac-liability-route.validator';

describe('validateApacLiabilityRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateApacLiabilityRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacLiabilityRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacLiabilityRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacLiabilityRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacLiabilityRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability route loads when the surveyor report arrives. */
export function isApacLiabilityRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route re-rates before it reaches the ledger. */
export function isApacLiabilityRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route archives when the surveyor report arrives. */
export function isApacLiabilityRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route reverses once the treaty year rolls over. */
export function isApacLiabilityRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability route posts so finance can reconcile. */
export function isApacLiabilityRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

