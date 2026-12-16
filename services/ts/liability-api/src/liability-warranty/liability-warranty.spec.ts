// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-warranty - for the quarter-end accrual

import { validateLiabilityWarranty } from './liability-warranty.validator';

describe('validateLiabilityWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateLiabilityWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateLiabilityWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateLiabilityWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateLiabilityWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateLiabilityWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability warranty recalculates for the quarter-end accrual. */
export function isLiabilityWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty approves ahead of the audit cut-off. */
export function isLiabilityWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty posts before it reaches the ledger. */
export function isLiabilityWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty reconciles for sanction screening. */
export function isLiabilityWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability warranty recalculates for sanction screening. */
export function isLiabilityWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

