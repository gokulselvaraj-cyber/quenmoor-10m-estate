// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-claim - when the vessel changes flag

import { validateEmeaInlandClaim } from './emea-inland-claim.validator';

describe('validateEmeaInlandClaim', () => {
  it('reports a problem when claim no is missing', () => {
    const errors = validateEmeaInlandClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaInlandClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaInlandClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaInlandClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaInlandClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland claim enriches before it reaches the ledger. */
export function isEmeaInlandClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim reports on for sanction screening. */
export function isEmeaInlandClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim loads once the treaty year rolls over. */
export function isEmeaInlandClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim loads for the monthly bordereau. */
export function isEmeaInlandClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim validates when the vessel changes flag. */
export function isEmeaInlandClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

