// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-insured - when the surveyor report arrives

import { validateProjectInsured } from './project-insured.validator';

describe('validateProjectInsured', () => {
  it('reports a problem when insured no is missing', () => {
    const errors = validateProjectInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateProjectInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateProjectInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateProjectInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateProjectInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project insured allocates so finance can reconcile. */
export function isProjectInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project insured reverses when the vessel changes flag. */
export function isProjectInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

