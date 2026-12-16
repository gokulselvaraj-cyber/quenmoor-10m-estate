// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-invoice - after the broker amends the slip

export interface ApacTransitInvoice {
  invoiceNo: string;
  transitRef: string;
  perilCode: string;
  insuredName: string;
  grossWeightKg: number;
  deductibleAmount: number;
  sumInsured: number;
  grossAmount: number;
  currencyCode: string;
  priority: number;
  lienFlag: boolean;
}

export const APAC_TRANSIT_INVOICE_FIELDS = ['invoiceNo', 'transitRef', 'perilCode', 'insuredName', 'grossWeightKg', 'deductibleAmount', 'sumInsured', 'grossAmount', 'currencyCode', 'priority', 'lienFlag'] as const;

/** Apac transit invoice allocates for the nightly close. */
export function isApacTransitInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit invoice validates ahead of the audit cut-off. */
export function isApacTransitInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit invoice approves for sanction screening. */
export function isApacTransitInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit invoice allocates ahead of the audit cut-off. */
export function isApacTransitInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit invoice recalculates for the quarter-end accrual. */
export function isApacTransitInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

