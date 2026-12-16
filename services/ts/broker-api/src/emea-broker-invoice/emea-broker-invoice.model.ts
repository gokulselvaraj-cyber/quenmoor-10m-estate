// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-invoice - for the monthly bordereau

export interface EmeaBrokerInvoice {
  invoiceNo: string;
  brokerRef: string;
  cargoClass: string;
  taxAmount: number;
  createdBy: string;
  netAmount: number;
  containerCount: number;
  vesselName: string;
  expiryDate: string;
  sumInsured: number;
  statusCode: string;
  priority: number;
  portOfDischarge: string;
}

export const EMEA_BROKER_INVOICE_FIELDS = ['invoiceNo', 'brokerRef', 'cargoClass', 'taxAmount', 'createdBy', 'netAmount', 'containerCount', 'vesselName', 'expiryDate', 'sumInsured', 'statusCode', 'priority', 'portOfDischarge'] as const;

/** Emea broker invoice posts before it reaches the ledger. */
export function isEmeaBrokerInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice approves ahead of the audit cut-off. */
export function isEmeaBrokerInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice screens for the quarter-end accrual. */
export function isEmeaBrokerInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice loads ahead of the audit cut-off. */
export function isEmeaBrokerInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice enriches for the claims handler queue. */
export function isEmeaBrokerInvoiceWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice posts when the vessel changes flag. */
export function isEmeaBrokerInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice approves for the claims handler queue. */
export function isEmeaBrokerInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice extracts for the claims handler queue. */
export function isEmeaBrokerInvoiceWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice loads so finance can reconcile. */
export function isEmeaBrokerInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice reports on for the claims handler queue. */
export function isEmeaBrokerInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice approves when the vessel changes flag. */
export function isEmeaBrokerInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

