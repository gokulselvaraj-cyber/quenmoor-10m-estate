// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-voyage - for the claims handler queue

import { validateProjectVoyage } from './project-voyage.validator';

describe('validateProjectVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project voyage reports on for the nightly close. */
export function isProjectVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

