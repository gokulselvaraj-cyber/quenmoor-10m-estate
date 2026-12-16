// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-endorsement - before it reaches the ledger

import { validateInlandEndorsement } from './inland-endorsement.validator';

describe('validateInlandEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland endorsement recalculates ahead of the audit cut-off. */
export function isInlandEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement validates before it reaches the ledger. */
export function isInlandEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement flags for the monthly bordereau. */
export function isInlandEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement loads after the broker amends the slip. */
export function isInlandEndorsementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement reverses for the monthly bordereau. */
export function isInlandEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland endorsement reverses ahead of the audit cut-off. */
export function isInlandEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement allocates so finance can reconcile. */
export function isInlandEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

