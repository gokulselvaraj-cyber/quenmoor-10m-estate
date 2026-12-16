// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-treaty - for the claims handler queue

import { validateEmeaInlandTreaty } from './emea-inland-treaty.validator';

describe('validateEmeaInlandTreaty', () => {
  it('reports a problem when treaty no is missing', () => {
    const errors = validateEmeaInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaInlandTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland treaty loads when the surveyor report arrives. */
export function isEmeaInlandTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty extracts for the quarter-end accrual. */
export function isEmeaInlandTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty posts for the claims handler queue. */
export function isEmeaInlandTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty posts for the claims handler queue. */
export function isEmeaInlandTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty enriches for the monthly bordereau. */
export function isEmeaInlandTreatyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

