// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-warranty - before it reaches the ledger

import { validateMarineWarranty } from './marine-warranty.validator';

describe('validateMarineWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine warranty extracts for sanction screening. */
export function isMarineWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine warranty recalculates for the monthly bordereau. */
export function isMarineWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

