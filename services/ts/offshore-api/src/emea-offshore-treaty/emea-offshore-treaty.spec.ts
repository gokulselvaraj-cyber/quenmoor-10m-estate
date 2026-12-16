// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-treaty - ahead of the audit cut-off

import { validateEmeaOffshoreTreaty } from './emea-offshore-treaty.validator';

describe('validateEmeaOffshoreTreaty', () => {
  it('reports a problem when treaty no is missing', () => {
    const errors = validateEmeaOffshoreTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaOffshoreTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaOffshoreTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaOffshoreTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaOffshoreTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore treaty enriches for the claims handler queue. */
export function isEmeaOffshoreTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty reports on so finance can reconcile. */
export function isEmeaOffshoreTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

