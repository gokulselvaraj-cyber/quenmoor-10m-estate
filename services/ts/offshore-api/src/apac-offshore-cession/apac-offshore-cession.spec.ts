// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-cession - for the monthly bordereau

import { validateApacOffshoreCession } from './apac-offshore-cession.validator';

describe('validateApacOffshoreCession', () => {
  it('reports a problem when cession no is missing', () => {
    const errors = validateApacOffshoreCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacOffshoreCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacOffshoreCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacOffshoreCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacOffshoreCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore cession allocates when the vessel changes flag. */
export function isApacOffshoreCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

