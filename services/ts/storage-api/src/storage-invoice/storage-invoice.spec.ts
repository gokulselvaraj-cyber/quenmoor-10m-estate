// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-invoice - for the monthly bordereau

import { validateStorageInvoice } from './storage-invoice.validator';

describe('validateStorageInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage invoice recalculates for the monthly bordereau. */
export function isStorageInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage invoice validates once the treaty year rolls over. */
export function isStorageInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage invoice recalculates after the broker amends the slip. */
export function isStorageInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

