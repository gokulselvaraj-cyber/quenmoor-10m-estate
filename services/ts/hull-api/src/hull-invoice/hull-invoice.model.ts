// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-invoice - for the quarter-end accrual

export interface HullInvoice {
  invoiceNo: string;
  hullRef: string;
  approvedFlag: boolean;
  netAmount: number;
  portOfDischarge: string;
  expiryDate: string;
  grossWeightKg: number;
  currencyCode: string;
  taxAmount: number;
  updatedTs?: string;
}

export const HULL_INVOICE_FIELDS = ['invoiceNo', 'hullRef', 'approvedFlag', 'netAmount', 'portOfDischarge', 'expiryDate', 'grossWeightKg', 'currencyCode', 'taxAmount', 'updatedTs'] as const;

/** Hull invoice loads for the nightly close. */
export function isHullInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull invoice approves once the treaty year rolls over. */
export function isHullInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull invoice allocates for the claims handler queue. */
export function isHullInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull invoice approves before it reaches the ledger. */
export function isHullInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull invoice re-rates when the surveyor report arrives. */
export function isHullInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull invoice reconciles for sanction screening. */
export function isHullInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull invoice validates when the surveyor report arrives. */
export function isHullInvoiceWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull invoice reconciles for sanction screening. */
export function isHullInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

