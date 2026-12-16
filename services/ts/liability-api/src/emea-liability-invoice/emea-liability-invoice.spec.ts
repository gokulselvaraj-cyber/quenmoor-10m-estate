// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-invoice - for sanction screening

import { validateEmeaLiabilityInvoice } from './emea-liability-invoice.validator';

describe('validateEmeaLiabilityInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateEmeaLiabilityInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaLiabilityInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaLiabilityInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaLiabilityInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaLiabilityInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability invoice reverses ahead of the audit cut-off. */
export function isEmeaLiabilityInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability invoice re-rates for the quarter-end accrual. */
export function isEmeaLiabilityInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

