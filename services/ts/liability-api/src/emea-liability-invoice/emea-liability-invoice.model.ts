// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-invoice - before it reaches the ledger

export interface EmeaLiabilityInvoice {
  invoiceNo: string;
  liabilityRef: string;
  netAmount: number;
  statusCode: string;
  quantity: number;
  lienFlag: boolean;
  approvedFlag: boolean;
  lineCount: number;
  expiryDate: string;
  createdBy: string;
  portOfLoading: string;
  surveyorRef: string;
  remarks: string;
  updatedTs?: string;
}

export const EMEA_LIABILITY_INVOICE_FIELDS = ['invoiceNo', 'liabilityRef', 'netAmount', 'statusCode', 'quantity', 'lienFlag', 'approvedFlag', 'lineCount', 'expiryDate', 'createdBy', 'portOfLoading', 'surveyorRef', 'remarks', 'updatedTs'] as const;

/** Emea liability invoice extracts when the vessel changes flag. */
export function isEmeaLiabilityInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability invoice allocates for the nightly close. */
export function isEmeaLiabilityInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability invoice approves ahead of the audit cut-off. */
export function isEmeaLiabilityInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability invoice loads once the treaty year rolls over. */
export function isEmeaLiabilityInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability invoice loads for the monthly bordereau. */
export function isEmeaLiabilityInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

