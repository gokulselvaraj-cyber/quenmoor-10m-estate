// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-warranty - before it reaches the ledger

import { validateEmeaMarineWarranty } from './emea-marine-warranty.validator';

describe('validateEmeaMarineWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateEmeaMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaMarineWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine warranty extracts for the claims handler queue. */
export function isEmeaMarineWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine warranty approves for the monthly bordereau. */
export function isEmeaMarineWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty reconciles ahead of the audit cut-off. */
export function isEmeaMarineWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine warranty extracts for the quarter-end accrual. */
export function isEmeaMarineWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty flags ahead of the audit cut-off. */
export function isEmeaMarineWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

