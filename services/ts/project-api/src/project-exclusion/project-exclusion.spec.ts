// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-exclusion - for sanction screening

import { validateProjectExclusion } from './project-exclusion.validator';

describe('validateProjectExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project exclusion allocates once the treaty year rolls over. */
export function isProjectExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

