// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-salvage - before it reaches the ledger

import { validateEmeaOffshoreSalvage } from './emea-offshore-salvage.validator';

describe('validateEmeaOffshoreSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateEmeaOffshoreSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaOffshoreSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaOffshoreSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaOffshoreSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaOffshoreSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore salvage loads so finance can reconcile. */
export function isEmeaOffshoreSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage extracts when the vessel changes flag. */
export function isEmeaOffshoreSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage extracts when the surveyor report arrives. */
export function isEmeaOffshoreSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

