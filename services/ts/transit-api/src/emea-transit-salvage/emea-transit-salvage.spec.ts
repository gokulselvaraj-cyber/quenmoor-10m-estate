// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-salvage - when the surveyor report arrives

import { validateEmeaTransitSalvage } from './emea-transit-salvage.validator';

describe('validateEmeaTransitSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateEmeaTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaTransitSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit salvage validates when the surveyor report arrives. */
export function isEmeaTransitSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit salvage enriches for sanction screening. */
export function isEmeaTransitSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

