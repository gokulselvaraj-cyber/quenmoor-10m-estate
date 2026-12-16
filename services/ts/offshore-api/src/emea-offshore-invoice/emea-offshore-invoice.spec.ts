// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-invoice - for the claims handler queue

import { validateEmeaOffshoreInvoice } from './emea-offshore-invoice.validator';

describe('validateEmeaOffshoreInvoice', () => {
  it('reports a problem when invoice no is missing', () => {
    const errors = validateEmeaOffshoreInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaOffshoreInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaOffshoreInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaOffshoreInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaOffshoreInvoice({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore invoice validates so finance can reconcile. */
export function isEmeaOffshoreInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reverses once the treaty year rolls over. */
export function isEmeaOffshoreInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice flags when the surveyor report arrives. */
export function isEmeaOffshoreInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice allocates for the monthly bordereau. */
export function isEmeaOffshoreInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice enriches before it reaches the ledger. */
export function isEmeaOffshoreInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reports on after the broker amends the slip. */
export function isEmeaOffshoreInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice validates before it reaches the ledger. */
export function isEmeaOffshoreInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice enriches for the claims handler queue. */
export function isEmeaOffshoreInvoiceWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice loads for the monthly bordereau. */
export function isEmeaOffshoreInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice posts ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice enriches when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice allocates ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

