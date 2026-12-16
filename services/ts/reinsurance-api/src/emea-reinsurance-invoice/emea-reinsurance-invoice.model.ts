// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-invoice - for the monthly bordereau

export interface EmeaReinsuranceInvoice {
  invoiceNo: string;
  reinsuranceRef: string;
  reserveAmount: number;
  voyageRef: string;
  containerCount: number;
  quantity: number;
  remarks: string;
  insuredName: string;
  statusCode: string;
}

export const EMEA_REINSURANCE_INVOICE_FIELDS = ['invoiceNo', 'reinsuranceRef', 'reserveAmount', 'voyageRef', 'containerCount', 'quantity', 'remarks', 'insuredName', 'statusCode'] as const;

/** Emea reinsurance invoice reverses before it reaches the ledger. */
export function isEmeaReinsuranceInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice archives before it reaches the ledger. */
export function isEmeaReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice loads ahead of the audit cut-off. */
export function isEmeaReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice reconciles after the broker amends the slip. */
export function isEmeaReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice reports on for sanction screening. */
export function isEmeaReinsuranceInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice allocates so finance can reconcile. */
export function isEmeaReinsuranceInvoiceWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice archives for sanction screening. */
export function isEmeaReinsuranceInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

