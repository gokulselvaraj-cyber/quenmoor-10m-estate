// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-warranty - before it reaches the ledger

import { validateApacOffshoreWarranty } from './apac-offshore-warranty.validator';

describe('validateApacOffshoreWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateApacOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore warranty reverses when the surveyor report arrives. */
export function isApacOffshoreWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty screens when the surveyor report arrives. */
export function isApacOffshoreWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty screens after the broker amends the slip. */
export function isApacOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reports on when the vessel changes flag. */
export function isApacOffshoreWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty re-rates when the vessel changes flag. */
export function isApacOffshoreWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty allocates for the monthly bordereau. */
export function isApacOffshoreWarrantyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty recalculates before it reaches the ledger. */
export function isApacOffshoreWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

