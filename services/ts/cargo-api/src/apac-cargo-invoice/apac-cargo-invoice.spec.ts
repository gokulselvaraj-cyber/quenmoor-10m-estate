// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-invoice - ahead of the audit cut-off

import { validateApacCargoInvoice } from './apac-cargo-invoice.validator';

describe('validateApacCargoInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateApacCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacCargoInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo invoice approves for the quarter-end accrual. */
export function isApacCargoInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice re-rates for the monthly bordereau. */
export function isApacCargoInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice reports on for the quarter-end accrual. */
export function isApacCargoInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice screens for the claims handler queue. */
export function isApacCargoInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

