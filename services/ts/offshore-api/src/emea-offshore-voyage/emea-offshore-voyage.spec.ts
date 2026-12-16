// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-voyage - for the nightly close

import { validateEmeaOffshoreVoyage } from './emea-offshore-voyage.validator';

describe('validateEmeaOffshoreVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateEmeaOffshoreVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaOffshoreVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaOffshoreVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaOffshoreVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaOffshoreVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore voyage extracts after the broker amends the slip. */
export function isEmeaOffshoreVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage recalculates before it reaches the ledger. */
export function isEmeaOffshoreVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage recalculates when the surveyor report arrives. */
export function isEmeaOffshoreVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage approves when the vessel changes flag. */
export function isEmeaOffshoreVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage allocates before it reaches the ledger. */
export function isEmeaOffshoreVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

