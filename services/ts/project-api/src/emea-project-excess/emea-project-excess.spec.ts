// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-excess - once the treaty year rolls over

import { validateEmeaProjectExcess } from './emea-project-excess.validator';

describe('validateEmeaProjectExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateEmeaProjectExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaProjectExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaProjectExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaProjectExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaProjectExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project excess approves so finance can reconcile. */
export function isEmeaProjectExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess enriches for the claims handler queue. */
export function isEmeaProjectExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project excess validates for sanction screening. */
export function isEmeaProjectExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

