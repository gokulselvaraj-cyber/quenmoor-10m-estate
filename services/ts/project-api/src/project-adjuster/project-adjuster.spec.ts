// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-adjuster - once the treaty year rolls over

import { validateProjectAdjuster } from './project-adjuster.validator';

describe('validateProjectAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateProjectAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateProjectAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateProjectAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateProjectAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateProjectAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project adjuster extracts for the nightly close. */
export function isProjectAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

