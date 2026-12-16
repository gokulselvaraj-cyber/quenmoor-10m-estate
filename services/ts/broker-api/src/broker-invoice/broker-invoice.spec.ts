// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-invoice - when the surveyor report arrives

import { validateBrokerInvoice } from './broker-invoice.validator';

describe('validateBrokerInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateBrokerInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker invoice enriches for the quarter-end accrual. */
export function isBrokerInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker invoice loads for the claims handler queue. */
export function isBrokerInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker invoice reports on for sanction screening. */
export function isBrokerInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker invoice archives once the treaty year rolls over. */
export function isBrokerInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice posts before it reaches the ledger. */
export function isBrokerInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice flags so finance can reconcile. */
export function isBrokerInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker invoice reconciles ahead of the audit cut-off. */
export function isBrokerInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice reconciles once the treaty year rolls over. */
export function isBrokerInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker invoice archives for the monthly bordereau. */
export function isBrokerInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

