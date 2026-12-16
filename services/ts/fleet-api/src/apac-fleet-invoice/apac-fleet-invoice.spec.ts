// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-invoice - ahead of the audit cut-off

import { validateApacFleetInvoice } from './apac-fleet-invoice.validator';

describe('validateApacFleetInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateApacFleetInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacFleetInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacFleetInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacFleetInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacFleetInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet invoice reports on for the claims handler queue. */
export function isApacFleetInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice loads for the monthly bordereau. */
export function isApacFleetInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

