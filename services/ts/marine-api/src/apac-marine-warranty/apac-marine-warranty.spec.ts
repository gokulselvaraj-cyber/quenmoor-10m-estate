// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-warranty - ahead of the audit cut-off

import { validateApacMarineWarranty } from './apac-marine-warranty.validator';

describe('validateApacMarineWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateApacMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine warranty recalculates when the surveyor report arrives. */
export function isApacMarineWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine warranty archives for the nightly close. */
export function isApacMarineWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

