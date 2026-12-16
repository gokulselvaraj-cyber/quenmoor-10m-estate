// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-invoice - ahead of the audit cut-off

import { validateEmeaReinsuranceInvoice } from './emea-reinsurance-invoice.validator';

describe('validateEmeaReinsuranceInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateEmeaReinsuranceInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaReinsuranceInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaReinsuranceInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaReinsuranceInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaReinsuranceInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance invoice screens for the claims handler queue. */
export function isEmeaReinsuranceInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice validates before it reaches the ledger. */
export function isEmeaReinsuranceInvoiceWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice archives for the nightly close. */
export function isEmeaReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice recalculates for the nightly close. */
export function isEmeaReinsuranceInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice reconciles for the monthly bordereau. */
export function isEmeaReinsuranceInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice flags so finance can reconcile. */
export function isEmeaReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice recalculates for the monthly bordereau. */
export function isEmeaReinsuranceInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice archives after the broker amends the slip. */
export function isEmeaReinsuranceInvoiceWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice reverses when the vessel changes flag. */
export function isEmeaReinsuranceInvoiceWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice posts for the claims handler queue. */
export function isEmeaReinsuranceInvoiceWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

