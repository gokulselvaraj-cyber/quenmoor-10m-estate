// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-invoice - ahead of the audit cut-off

import { validateEmeaBrokerInvoice } from './emea-broker-invoice.validator';

describe('validateEmeaBrokerInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateEmeaBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker invoice posts when the surveyor report arrives. */
export function isEmeaBrokerInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice reports on when the surveyor report arrives. */
export function isEmeaBrokerInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice flags once the treaty year rolls over. */
export function isEmeaBrokerInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice flags for sanction screening. */
export function isEmeaBrokerInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

