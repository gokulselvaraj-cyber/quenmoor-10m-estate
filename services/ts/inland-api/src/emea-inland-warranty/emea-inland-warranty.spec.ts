// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-warranty - when the vessel changes flag

import { validateEmeaInlandWarranty } from './emea-inland-warranty.validator';

describe('validateEmeaInlandWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateEmeaInlandWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaInlandWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaInlandWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaInlandWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaInlandWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland warranty recalculates for the quarter-end accrual. */
export function isEmeaInlandWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty extracts for the monthly bordereau. */
export function isEmeaInlandWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty reverses ahead of the audit cut-off. */
export function isEmeaInlandWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty allocates when the vessel changes flag. */
export function isEmeaInlandWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

