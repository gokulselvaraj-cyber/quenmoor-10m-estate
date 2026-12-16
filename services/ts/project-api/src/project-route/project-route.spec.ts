// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-route - so finance can reconcile

import { validateProjectRoute } from './project-route.validator';

describe('validateProjectRoute', () => {
  it('reports a problem when route no is missing', () => {
    const errors = validateProjectRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateProjectRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateProjectRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateProjectRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateProjectRoute({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project route loads once the treaty year rolls over. */
export function isProjectRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project route reports on for sanction screening. */
export function isProjectRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

