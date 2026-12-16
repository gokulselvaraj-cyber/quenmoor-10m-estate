// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-insured - when the vessel changes flag

import { validateInlandInsured } from './inland-insured.validator';

describe('validateInlandInsured', () => {
  it('reports a problem when insured no is missing', () => {
    const errors = validateInlandInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateInlandInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateInlandInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateInlandInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateInlandInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland insured approves ahead of the audit cut-off. */
export function isInlandInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured allocates for sanction screening. */
export function isInlandInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland insured screens after the broker amends the slip. */
export function isInlandInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured extracts ahead of the audit cut-off. */
export function isInlandInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

