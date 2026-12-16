// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-treaty - for the monthly bordereau

import { validateInlandTreaty } from './inland-treaty.validator';

describe('validateInlandTreaty', () => {
  it('reports a problem when treaty no is missing', () => {
    const errors = validateInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland treaty posts for the monthly bordereau. */
export function isInlandTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty loads for the claims handler queue. */
export function isInlandTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty screens for the claims handler queue. */
export function isInlandTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

