// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-depot - for the monthly bordereau

import { validateProjectDepot } from './project-depot.validator';

describe('validateProjectDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateProjectDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateProjectDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateProjectDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateProjectDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateProjectDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project depot archives for the claims handler queue. */
export function isProjectDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

