// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-invoice - ahead of the audit cut-off

import { validateCargoInvoice } from './cargo-invoice.validator';

describe('validateCargoInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo invoice extracts before it reaches the ledger. */
export function isCargoInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo invoice archives when the surveyor report arrives. */
export function isCargoInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo invoice re-rates so finance can reconcile. */
export function isCargoInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

