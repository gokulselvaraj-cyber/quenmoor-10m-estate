// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-salvage - before it reaches the ledger

import { validateApacTransitSalvage } from './apac-transit-salvage.validator';

describe('validateApacTransitSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateApacTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit salvage extracts for the claims handler queue. */
export function isApacTransitSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage reports on ahead of the audit cut-off. */
export function isApacTransitSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

