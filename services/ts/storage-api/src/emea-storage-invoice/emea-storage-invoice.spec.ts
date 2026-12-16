// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-invoice - for the claims handler queue

import { validateEmeaStorageInvoice } from './emea-storage-invoice.validator';

describe('validateEmeaStorageInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateEmeaStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaStorageInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage invoice recalculates when the vessel changes flag. */
export function isEmeaStorageInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage invoice extracts for the quarter-end accrual. */
export function isEmeaStorageInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage invoice posts for the nightly close. */
export function isEmeaStorageInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage invoice enriches after the broker amends the slip. */
export function isEmeaStorageInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage invoice recalculates once the treaty year rolls over. */
export function isEmeaStorageInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage invoice allocates before it reaches the ledger. */
export function isEmeaStorageInvoiceWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

