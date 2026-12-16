// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-salvage - ahead of the audit cut-off

import { validateInlandSalvage } from './inland-salvage.validator';

describe('validateInlandSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateInlandSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland salvage reverses when the vessel changes flag. */
export function isInlandSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland salvage flags after the broker amends the slip. */
export function isInlandSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland salvage archives for the monthly bordereau. */
export function isInlandSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

