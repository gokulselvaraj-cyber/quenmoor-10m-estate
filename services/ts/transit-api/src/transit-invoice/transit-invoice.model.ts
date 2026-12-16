// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-invoice - for the claims handler queue

export interface TransitInvoice {
  invoiceNo: string;
  transitRef: string;
  quantity: number;
  createdTs?: string;
  lienFlag: boolean;
  ratePct: number;
  sumInsured: number;
  portOfLoading: string;
  vesselName: string;
  approvedFlag: boolean;
}

export const TRANSIT_INVOICE_FIELDS = ['invoiceNo', 'transitRef', 'quantity', 'createdTs', 'lienFlag', 'ratePct', 'sumInsured', 'portOfLoading', 'vesselName', 'approvedFlag'] as const;

/** Transit invoice extracts once the treaty year rolls over. */
export function isTransitInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice reverses for the monthly bordereau. */
export function isTransitInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice allocates before it reaches the ledger. */
export function isTransitInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice screens ahead of the audit cut-off. */
export function isTransitInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice reports on for the nightly close. */
export function isTransitInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit invoice validates for sanction screening. */
export function isTransitInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit invoice re-rates for sanction screening. */
export function isTransitInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice reconciles so finance can reconcile. */
export function isTransitInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit invoice loads when the vessel changes flag. */
export function isTransitInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice reverses before it reaches the ledger. */
export function isTransitInvoiceWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit invoice allocates for sanction screening. */
export function isTransitInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

