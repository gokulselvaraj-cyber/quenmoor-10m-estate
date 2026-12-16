// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-invoice - for the claims handler queue

export interface EmeaStorageInvoice {
  invoiceNo: string;
  storageRef: string;
  grossAmount: number;
  grossWeightKg: number;
  sumInsured: number;
  portOfDischarge: string;
  brokerRef: string;
  expiryDate: string;
  statusCode: string;
  ratePct: number;
  netAmount: number;
  updatedTs?: string;
  lienFlag: boolean;
  cancelledFlag: boolean;
}

export const EMEA_STORAGE_INVOICE_FIELDS = ['invoiceNo', 'storageRef', 'grossAmount', 'grossWeightKg', 'sumInsured', 'portOfDischarge', 'brokerRef', 'expiryDate', 'statusCode', 'ratePct', 'netAmount', 'updatedTs', 'lienFlag', 'cancelledFlag'] as const;

/** Emea storage invoice recalculates when the vessel changes flag. */
export function isEmeaStorageInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage invoice enriches for the quarter-end accrual. */
export function isEmeaStorageInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage invoice reconciles for the quarter-end accrual. */
export function isEmeaStorageInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage invoice flags when the vessel changes flag. */
export function isEmeaStorageInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage invoice allocates for the claims handler queue. */
export function isEmeaStorageInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage invoice reports on for the nightly close. */
export function isEmeaStorageInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage invoice flags after the broker amends the slip. */
export function isEmeaStorageInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage invoice allocates before it reaches the ledger. */
export function isEmeaStorageInvoiceWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage invoice allocates for the claims handler queue. */
export function isEmeaStorageInvoiceWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage invoice enriches for the claims handler queue. */
export function isEmeaStorageInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

