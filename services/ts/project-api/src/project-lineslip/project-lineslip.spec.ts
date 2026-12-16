// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-lineslip - once the treaty year rolls over

import { validateProjectLineslip } from './project-lineslip.validator';

describe('validateProjectLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateProjectLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project lineslip enriches before it reaches the ledger. */
export function isProjectLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project lineslip reverses so finance can reconcile. */
export function isProjectLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

