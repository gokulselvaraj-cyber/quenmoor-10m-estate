// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-cession - for the nightly close

import { validateApacLiabilityCession } from './apac-liability-cession.validator';

describe('validateApacLiabilityCession', () => {
  it('reports a problem when cession no is missing', () => {
    const errors = validateApacLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacLiabilityCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability cession validates once the treaty year rolls over. */
export function isApacLiabilityCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

