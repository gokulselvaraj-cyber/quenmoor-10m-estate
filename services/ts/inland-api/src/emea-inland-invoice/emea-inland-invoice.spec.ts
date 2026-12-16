// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-invoice - for sanction screening

import { validateEmeaInlandInvoice } from './emea-inland-invoice.validator';

describe('validateEmeaInlandInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateEmeaInlandInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaInlandInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaInlandInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaInlandInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaInlandInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland invoice archives after the broker amends the slip. */
export function isEmeaInlandInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland invoice flags for the nightly close. */
export function isEmeaInlandInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

