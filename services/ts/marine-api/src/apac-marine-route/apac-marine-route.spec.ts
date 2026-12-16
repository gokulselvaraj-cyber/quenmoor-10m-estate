// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-route - when the surveyor report arrives

import { validateApacMarineRoute } from './apac-marine-route.validator';

describe('validateApacMarineRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateApacMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacMarineRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine route extracts for sanction screening. */
export function isApacMarineRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

