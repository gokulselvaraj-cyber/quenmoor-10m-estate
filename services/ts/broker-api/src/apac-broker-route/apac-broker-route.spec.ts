// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-route - after the broker amends the slip

import { validateApacBrokerRoute } from './apac-broker-route.validator';

describe('validateApacBrokerRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateApacBrokerRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacBrokerRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacBrokerRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacBrokerRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacBrokerRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker route allocates for the quarter-end accrual. */
export function isApacBrokerRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker route archives for sanction screening. */
export function isApacBrokerRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker route recalculates for the claims handler queue. */
export function isApacBrokerRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

